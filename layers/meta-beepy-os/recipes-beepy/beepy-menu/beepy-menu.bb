SUMMARY = "Beepy menu launcher"
DESCRIPTION = "Minimal menu app for Beepy device"
LICENSE = "CLOSED"

FILESEXTRAPATHS:prepend := "${THISDIR}/files:"

SRC_URI = "file://beepy-menu"

inherit allarch

do_install() {
    install -d ${D}${bindir}
    install -m 0755 ${UNPACKDIR}/beepy-menu ${D}${bindir}/beepy-menu
}

FILES:${PN} = "${bindir}/beepy-menu"
