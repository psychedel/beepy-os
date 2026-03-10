FILESEXTRAPATHS:prepend := "${THISDIR}/files:"

SRC_URI += "file://beepy-sudoers"

do_install:append() {
    install -d ${D}${sysconfdir}/sudoers.d
    install -m 0440 ${UNPACKDIR}/beepy-sudoers ${D}${sysconfdir}/sudoers.d/beepy-sudoers
}
