FILESEXTRAPATHS:prepend := "${THISDIR}/files:"
SYSTEMD_AUTO_ENABLE = "enable"

SRC_URI += "file://usb0.network file://getty-usb.service"

PACKAGECONFIG:append = " networkd resolved"

do_install:append:colorberry-rpi () {
    install -d ${D}${sysconfdir}/systemd/network
    install -m 0644 ${WORKDIR}/sources-unpack/usb0.network ${D}${sysconfdir}/systemd/network/

    install -d ${D}${systemd_system_unitdir}
    install -m 0644 ${WORKDIR}/sources-unpack/getty-usb.service ${D}${systemd_system_unitdir}

    install -d ${D}${systemd_system_unitdir}/multi-user.target.wants
    ln -sf ../getty-usb.service ${D}${systemd_system_unitdir}/multi-user.target.wants/

    install -d ${D}${sysconfdir}/systemd/system/multi-user.target.wants
    ln -sf /lib/systemd/system/systemd-networkd.service ${D}${sysconfdir}/systemd/system/multi-user.target.wants/
}
