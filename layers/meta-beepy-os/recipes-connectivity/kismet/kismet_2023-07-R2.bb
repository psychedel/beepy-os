SUMMARY = "Wireless network detector, sniffer, and IDS"
DESCRIPTION = "Kismet is a wireless network and device detector, sniffer, \
               wardriving tool, and WIDS (wireless intrusion detection) framework. \
               Works with WiFi interfaces in monitor mode (e.g. via Nexmon on RPi Zero 2W)."
HOMEPAGE   = "https://www.kismetwireless.net/"
LICENSE    = "GPL-2.0-only"
LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/GPL-2.0-only;md5=801f80980d171dd6425610833a22dbe6"

# ---------------------------------------------------------------------------
# Source
# ---------------------------------------------------------------------------
PV = "2023-07-R2"

#SRC_URI = "https://github.com/kismetwireless/kismet/archive/refs/tags/kismet-${PV}.tar.gz"
#SRC_URI[sha256sum] = "e8af86a3990f54fc9ab1a9b83faa5d101764e05e140a980178d3ad66b6b49ae1"

#branch=kismet-${PV}
#SRC_URI = "git://github.com/kismetwireless/kismet.git;protocol=https"
SRC_URI = "git://github.com/kismetwireless/kismet.git;protocol=https;nobranch=1"
SRCREV = "a7dd46e3fc75fbc1c638a98d80fe37751df335e2"

S = "${WORKDIR}/git"

# ---------------------------------------------------------------------------
# Build
# ---------------------------------------------------------------------------
inherit autotools-brokensep pkgconfig useradd python3native

# Required:
#   libpcap    — raw packet capture
#   libnl      — netlink (WiFi interface control)
#   libcap     — POSIX capabilities (setuid capture helpers)
#   openssl    — TLS for the web API
#   sqlite3    — logging database
#   zlib       — compression
#   libwebsockets — built-in web UI
#
# Optional (disabled for embedded):
#   gpsd, ubertooth, rtl-sdr, lm-sensors, libnm, libusb
DEPENDS = " \
    libpcap \
    libnl \
    libcap \
    openssl \
    sqlite3 \
    zlib \
    libwebsockets \
    protobuf \
    protobuf-native \
    protobuf-c \
    protobuf-c-native \
    libusb1 \
"
# pkg-config-native pkgconf-native 


EXTRA_OECONF = " \
    --disable-python-tools \
    --disable-wifi-coconut \
    PROTOC=${STAGING_BINDIR_NATIVE}/protoc \
    PROTOC_C=${STAGING_BINDIR_NATIVE}/protoc-c \
"

# ---------------------------------------------------------------------------
# Install
# ---------------------------------------------------------------------------
# kismet_cap_* helpers need cap_net_admin/cap_net_raw — set group-suid via
# the kismet group so unprivileged users can run captures.
do_install:append() {
    if [ -d "${D}${bindir}" ]; then
        for cap_bin in ${D}${bindir}/kismet_cap_*; do
            [ -f "${cap_bin}" ] || continue
            chown root:kismet "${cap_bin}" || true
            chmod 2750 "${cap_bin}" || true
        done
    fi

    # Persistent run/log directories
    install -d -m 0750 ${D}/var/lib/kismet
    install -d -m 0750 ${D}/var/log/kismet

    # Default config pointing logs to /var/log/kismet
    if [ -f "${D}${sysconfdir}/kismet/kismet_httpd.conf" ]; then
        sed -i 's|log_prefix=.*|log_prefix=/var/log/kismet|g' \
            ${D}${sysconfdir}/kismet/kismet_httpd.conf || true
    fi

    # Remove python capture helpers installed into /usr/local; we don't
    # ship them on this target and they pull in large dependencies.
    rm -rf ${D}/usr/local

    if [ -d "${D}/var/volatile" ]; then
        rm -rf ${D}/var/volatile
    fi

}

# ---------------------------------------------------------------------------
# User / group
# ---------------------------------------------------------------------------
USERADD_PACKAGES = "${PN}"
USERADD_PARAM:${PN} = " \
    --system \
    --home-dir /var/lib/kismet \
    --shell /bin/false \
    --user-group \
    kismet \
"

# ---------------------------------------------------------------------------
# Runtime dependencies
# ---------------------------------------------------------------------------
RDEPENDS:${PN} = " \
    libpcap \
    libnl \
    libcap \
    openssl \
    sqlite3 \
    zlib \
    libwebsockets \
    protobuf \
    protobuf-c \
    libusb1 \
    beepy-monitor-mode \
"

# ---------------------------------------------------------------------------
# Files
# ---------------------------------------------------------------------------
FILES:${PN} += " \
    ${sysconfdir}/kismet/ \
    ${datadir}/kismet/ \
    /var/lib/kismet \
    /var/log/kismet \
"

INSANE_SKIP:${PN} += "empty-dirs"
