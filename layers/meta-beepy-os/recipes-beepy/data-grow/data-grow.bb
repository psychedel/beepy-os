SUMMARY = "Grow data partition on first boot"
LICENSE = "CLOSED"

FILESEXTRAPATHS:prepend := "${THISDIR}/files:"

SRC_URI = " \
    file://data-grow.service \
    file://data-grow.sh \
"

DEPENDS = "util-linux e2fsprogs"

inherit systemd

SYSTEMD_SERVICE:${PN} = "data-grow.service"
SYSTEMD_AUTO_ENABLE:${PN} = "enable"

do_install() {
    install -d ${D}${systemd_system_unitdir}
    install -m 0644 ${UNPACKDIR}/data-grow.service \
        ${D}${systemd_system_unitdir}/data-grow.service

    install -d ${D}${bindir}
    install -m 0755 ${UNPACKDIR}/data-grow.sh \
        ${D}${bindir}/data-grow.sh
}

RDEPENDS:${PN} = "util-linux-sfdisk util-linux-partx e2fsprogs-resize2fs exfatprogs"

FILES:${PN} = " \
    ${systemd_system_unitdir}/data-grow.service \
    ${bindir}/data-grow.sh \
"
