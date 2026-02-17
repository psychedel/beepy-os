FILESEXTRAPATHS:prepend := "${THISDIR}/files:"

SRC_URI += " \
    file://config \
    file://sway.service \
    file://dbus-session-root.service \
"

inherit systemd

SYSTEMD_SERVICE:${PN} = "sway.service dbus-session-root.service"

do_install:append() {
    # sway config
    install -d ${D}${sysconfdir}/sway
    install -m 0644 ${UNPACKDIR}/config ${D}${sysconfdir}/sway/config

    # systemd service
    install -d ${D}${systemd_system_unitdir}
    install -m 0644 ${UNPACKDIR}/sway.service ${D}${systemd_system_unitdir}/sway.service
    install -m 0644 ${UNPACKDIR}/dbus-session-root.service ${D}${systemd_system_unitdir}/dbus-session-root.service
}
