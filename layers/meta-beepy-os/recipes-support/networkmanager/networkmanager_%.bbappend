FILESEXTRAPATHS:prepend := "${THISDIR}/files:"

PACKAGECONFIG:append = " wifi"


SRC_URI += "file://NetworkManager.conf"

do_install:append() {
    install -d ${D}${sysconfdir}/NetworkManager
    install -m 0644 ${UNPACKDIR}/NetworkManager.conf ${D}${sysconfdir}/NetworkManager/NetworkManager.conf
}