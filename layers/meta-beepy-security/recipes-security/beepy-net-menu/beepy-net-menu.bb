SUMMARY = "Beepy network security menu"
DESCRIPTION = "Terminal menu for WiFi monitor mode, packet capture, \
aircrack-ng, wifite, bettercap and nmap."
LICENSE = "CLOSED"

FILESEXTRAPATHS:prepend := "${THISDIR}/files:"

SRC_URI = "file://beepy-net-menu"

inherit allarch

do_install() {
    install -d ${D}${bindir}
    install -m 0755 ${UNPACKDIR}/beepy-net-menu ${D}${bindir}/beepy-net-menu
}

FILES:${PN} = "${bindir}/beepy-net-menu"

RDEPENDS:${PN} = "\
    bash \
    iw \
    iproute2 \
    tcpdump \
    aircrack-ng \
    nmap \
    bettercap \
    wifite \
    networkmanager \
    networkmanager-nmcli \
    fixradiotap \
"