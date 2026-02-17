FILESEXTRAPATHS:prepend := "${THISDIR}/files:"

SRC_URI:append = " file://51-local.conf"

do_install:append() {
    install -m 0644 ${UNPACKDIR}/51-local.conf ${D}${sysconfdir}/fonts/conf.d/51-local.conf
}

FILES:${PN} += "${sysconfdir}/fonts/conf.d/51-local.conf"
