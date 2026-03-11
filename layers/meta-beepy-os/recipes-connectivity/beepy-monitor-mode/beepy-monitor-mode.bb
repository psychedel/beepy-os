SUMMARY = "WiFi monitor mode for Raspberry Pi Zero 2W via Nexmon"
DESCRIPTION = "Installs the Nexmon-patched brcmfmac43430 firmware and a \
               monitor-mode toggle script. Enables IEEE 802.11 monitor mode \
               on the BCM43430A1 wireless chip used on RPi Zero 2W."

# Nexmon is GPL-2.0-only; our scripts are CLOSED (no redistribution intent).
LICENSE = "GPL-2.0-only & CLOSED"
LIC_FILES_CHKSUM = "file://LICENSE.txt;md5=df8abedd9986daf96019ba63c4362b6a"

# ---------------------------------------------------------------------------
# Sources
# ---------------------------------------------------------------------------
# Nexmon firmware version note:
#   Chip:     BCM43430A1  (identified as such by brcmfmac on RPi Zero 2W)
#   Firmware: 7.45.41.46  (must downgrade from the shipping 7.45.96.x)
#   See: https://github.com/rudyrdx/Raspberry-Pi-Zero-2w/blob/main/Monitor%20Mode.md
#
SRC_URI = " \
    file://brcmfmac43430-sdio.bin \
    file://brcmfmac43430-sdio.txt \
    file://LICENSE.txt \
    file://monitor-mode.sh \
    file://beepy-wifi-restore.service \
"

inherit systemd

SYSTEMD_SERVICE:${PN} = "beepy-wifi-restore.service"
SYSTEMD_AUTO_ENABLE:${PN} = "enable"

PV = "1.0"
S  = "${WORKDIR}/sources-unpack"

NEXMON_FW_SRC    = "${S}/brcmfmac43430-sdio.bin"
NEXMON_NVRAM_SRC = "${S}/brcmfmac43430-sdio.txt"

# No compilation needed: the nexmon repo ships pre-built firmware blobs
# under firmwares/<chip>/<fw_ver>/ for direct use.
do_compile[noexec] = "1"

do_install() {
    # Install the Nexmon-patched firmware blob
    install -d ${D}/usr/share/nexmon
    install -m 0644 ${NEXMON_FW_SRC} \
        ${D}/usr/share/nexmon/brcmfmac43430-sdio.bin
    if [ -f ${NEXMON_NVRAM_SRC} ]; then
        install -m 0644 ${NEXMON_NVRAM_SRC} \
            ${D}/usr/share/nexmon/brcmfmac43430-sdio.txt
    fi

    # Install the monitor-mode toggle script
    install -d ${D}${bindir}
    install -m 0755 ${S}/monitor-mode.sh \
        ${D}${bindir}/monitor-mode.sh

    # Install early-boot restore service
    install -d ${D}${systemd_system_unitdir}
    install -m 0644 ${S}/beepy-wifi-restore.service \
        ${D}${systemd_system_unitdir}/beepy-wifi-restore.service
}

# Runtime dependencies:
#   iw     - set interface type (monitor / managed)
#   kmod   - rmmod / modprobe brcmfmac
RDEPENDS:${PN} = "iw kmod nexutil"

FILES:${PN} = " \
    /usr/share/nexmon \
    ${bindir}/monitor-mode.sh \
    ${systemd_system_unitdir}/beepy-wifi-restore.service \
"
