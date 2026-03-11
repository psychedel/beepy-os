#!/bin/sh
# monitor-mode.sh - Toggle WiFi monitor mode using Nexmon-patched firmware

set -e

IFACE="${IFACE:-wlan0}"
MON_IFACE="${MON_IFACE:-mon0}"
FW_NAME="brcmfmac43430-sdio.bin"
FW_TARGETS="
    /lib/firmware/brcm/brcmfmac43430-sdio.bin
    /usr/lib/firmware/brcm/brcmfmac43430-sdio.bin
    /lib/firmware/brcm/brcmfmac43430-sdio.raspberrypi,model-zero-2-w.bin
    /usr/lib/firmware/brcm/brcmfmac43430-sdio.raspberrypi,model-zero-2-w.bin
    /lib/firmware/cypress/cyfmac43430-sdio.bin
    /usr/lib/firmware/cypress/cyfmac43430-sdio.bin
    /lib/firmware/cypress/cyfmac43430-sdio.raspberrypi,model-zero-2-w.bin
    /usr/lib/firmware/cypress/cyfmac43430-sdio.raspberrypi,model-zero-2-w.bin
"
CLM_NAME="brcmfmac43430-sdio.clm_blob"
CLM_TARGETS="
    /lib/firmware/brcm/${CLM_NAME}
    /usr/lib/firmware/brcm/${CLM_NAME}
    /lib/firmware/brcm/brcmfmac43430-sdio.raspberrypi,model-zero-2-w.clm_blob
    /usr/lib/firmware/brcm/brcmfmac43430-sdio.raspberrypi,model-zero-2-w.clm_blob
    /lib/firmware/cypress/cyfmac43430-sdio.clm_blob
    /usr/lib/firmware/cypress/cyfmac43430-sdio.clm_blob
    /lib/firmware/cypress/cyfmac43430-sdio.raspberrypi,model-zero-2-w.clm_blob
    /usr/lib/firmware/cypress/cyfmac43430-sdio.raspberrypi,model-zero-2-w.clm_blob
"
NEXMON_FW="/usr/share/nexmon/${FW_NAME}"
STOCK_FW="/usr/share/nexmon/${FW_NAME}.stock"
NEXMON_CLM="/usr/share/nexmon/${CLM_NAME}"
STOCK_CLM="/usr/share/nexmon/${CLM_NAME}.stock"
PRIMARY_FW=""

die() {
    echo "Error: $*" >&2
    exit 1
}

discover_primary_fw() {
    for path in ${FW_TARGETS}; do
        if [ -f "${path}" ]; then
            PRIMARY_FW="${path}"
            return
        fi
    done
    PRIMARY_FW="/lib/firmware/brcm/${FW_NAME}"
}

backup_stock_firmware() {
    [ -f "${STOCK_FW}" ] && return 0
    discover_primary_fw
    if [ -f "${PRIMARY_FW}" ]; then
        cp "${PRIMARY_FW}" "${STOCK_FW}"
        echo "Stock firmware saved to ${STOCK_FW}"
    else
        echo "Warning: primary firmware ${PRIMARY_FW} missing; skipping backup."
    fi
}

backup_stock_clm() {
    [ -f "${STOCK_CLM}" ] && return 0
    for path in ${CLM_TARGETS}; do
        if [ -f "${path}" ]; then
            cp "${path}" "${STOCK_CLM}"
            echo "Stock CLM blob saved to ${STOCK_CLM}"
            return 0
        fi
    done
    echo "Warning: No CLM blob found to back up."
}

copy_fw_to_targets() {
    src="$1"
    shift
    for dst in "$@"; do
        dir=$(dirname "${dst}")
        mkdir -p "${dir}"
        cp "${src}" "${dst}"
        chmod 0644 "${dst}"
    done
}

reload_driver() {
    echo "Reloading brcmfmac driver..."
    ip link set "${IFACE}" down 2>/dev/null || true
    rmmod brcmfmac 2>/dev/null || true
    rmmod brcmutil 2>/dev/null || true
    sleep 1
    modprobe brcmfmac
    local timeout=15
    while [ "${timeout}" -gt 0 ]; do
        ip link show "${IFACE}" >/dev/null 2>&1 && return 0
        sleep 1
        timeout=$((timeout - 1))
    done
    echo "Error: ${IFACE} did not appear after driver reload (firmware may have crashed)" >&2
    return 1
}

cmd_start() {
    CHANNEL="${2:-}"
    echo "Enabling monitor mode on ${IFACE}..."
    [ -f "${NEXMON_FW}" ] || die "Nexmon firmware not found at ${NEXMON_FW}"

    backup_stock_firmware
    backup_stock_clm
    copy_fw_to_targets "${NEXMON_FW}" ${FW_TARGETS}
    # Nexmon firmware does not support CLM loading via IOCTL.
    # The patched brcmfmac driver uses firmware_request_nowarn to load CLM
    # from the filesystem; if no file is found it skips CLM gracefully.
    # Remove all CLM blobs so the driver skips CLM initialization entirely.
    for path in ${CLM_TARGETS}; do
        rm -f "${path}" 2>/dev/null || true
    done
    sync

    reload_driver || die "${IFACE} did not appear after driver reload (nexmon firmware crash?)"

    # Stop NetworkManager and wpa_supplicant so they cannot reset monitor mode
    # by sending scan/associate/power-management ioctls to the firmware.
    systemctl stop NetworkManager 2>/dev/null || true
    systemctl stop wpa_supplicant 2>/dev/null || true

    # Take wlan0 down before type change (required to modify ndev->type).
    ip link set "${IFACE}" down 2>/dev/null || true

    # Change wlan0 to monitor type.
    # With the brcmfmac-nexmon-arphrd-monitor-fix.patch applied, this also sets
    # ndev->type = ARPHRD_IEEE80211_RADIOTAP on wlan0 so that:
    #   - tcpdump reports link-type IEEE802_11_RADIO (not EN10MB)
    #   - brcmf_net_mon_open sends BRCMF_C_SET_MONITOR=2 to firmware
    # Nexmon firmware always delivers captured frames via ifidx=0 (wlan0),
    # so wlan0 is the correct capture interface - not a secondary mon0.
    iw dev "${IFACE}" set type monitor \
        || die "Failed to set monitor type on ${IFACE}"

    ip link set "${IFACE}" up \
        || die "Failed to bring up ${IFACE}"

    # Disable power save so the firmware receives frames not destined to our MAC.
    iw dev "${IFACE}" set power_save off 2>/dev/null || true

    # Set channel via the nexmon set_monitor_channel callback.
    if [ -n "${CHANNEL}" ]; then
        iw dev "${IFACE}" set channel "${CHANNEL}" \
            || echo "Warning: failed to set channel ${CHANNEL}"
    fi

    # Activate radiotap capture in nexmon firmware via NETLINK_USER=31 ioctl.
    nexutil -m 2 || echo "Warning: nexutil failed; packet capture may not work"

    # Verify firmware actually entered monitor mode.
    MON_VAL=$(nexutil -g 2>/dev/null | awk '{print $NF}')
    if [ "${MON_VAL}" = "2" ]; then
        echo "Firmware monitor mode confirmed (mode=2, radiotap)"
    else
        echo "Warning: firmware monitor mode=${MON_VAL:-unknown}, expected 2; capture may not work"
    fi

    echo "Monitor mode enabled on ${IFACE}"
    if [ -z "${CHANNEL}" ]; then
        echo "Set channel with: iw dev ${IFACE} set channel <N>"
    fi
    echo "Capture with: tcpdump -i ${IFACE}"
    iw dev "${IFACE}" info
}

cmd_stop() {
    echo "Disabling monitor mode..."
    if [ -f "${STOCK_FW}" ]; then
        copy_fw_to_targets "${STOCK_FW}" ${FW_TARGETS}
        [ -f "${STOCK_CLM}" ] && copy_fw_to_targets "${STOCK_CLM}" ${CLM_TARGETS}
        sync
        reload_driver
    else
        echo "Warning: No stock firmware backup found; resetting interface only."
    fi
    echo "Managed mode restored on ${IFACE}"
    systemctl start NetworkManager 2>/dev/null || true
}

cmd_restore() {
    # Early-boot firmware restore: run BEFORE brcmfmac driver loads.
    # Only touches firmware files — no rmmod/modprobe/iw needed.
    [ -f "${STOCK_FW}" ] || { echo "No stock firmware backup found; nothing to restore."; exit 0; }

    discover_primary_fw
    if [ ! -f "${PRIMARY_FW}" ]; then
        echo "No active firmware found in standard paths; nothing to restore."
        exit 0
    fi

    if cmp -s "${PRIMARY_FW}" "${NEXMON_FW}" 2>/dev/null; then
        echo "Nexmon firmware detected, restoring stock before driver load..."
        copy_fw_to_targets "${STOCK_FW}" ${FW_TARGETS}
        if [ -f "${STOCK_CLM}" ]; then
            copy_fw_to_targets "${STOCK_CLM}" ${CLM_TARGETS}
        fi
        sync
        echo "Stock firmware restored; brcmfmac will load in managed mode."
    else
        echo "Stock firmware already active; nothing to restore."
    fi
}

cmd_status() {
    iw dev "${IFACE}" info >/dev/null 2>&1 \
        || { echo "Interface ${IFACE} not found"; exit 1; }

    MODE=$(iw dev "${IFACE}" info | awk '/type/{print $2}')
    echo "${IFACE} mode: ${MODE:-unknown}"

    discover_primary_fw
    if [ -f "${PRIMARY_FW}" ] && cmp -s "${PRIMARY_FW}" "${NEXMON_FW}" 2>/dev/null; then
        echo "Firmware: nexmon (patched)"
    elif [ -f "${PRIMARY_FW}" ] && cmp -s "${PRIMARY_FW}" "${STOCK_FW}" 2>/dev/null; then
        echo "Firmware: stock"
    else
        echo "Firmware: unknown"
    fi
}

case "$1" in
    start|enable)   cmd_start "$@" ;;
    stop|disable)   cmd_stop ;;
    restore)        cmd_restore ;;
    status)         cmd_status ;;
    *)
        echo "Usage: $0 {start <channel>|stop|restore|status}"
        exit 1
        ;;
esac
