SUMMARY = "Inject SSH keys on first boot"
LICENSE = "MIT"

SRC_URI += " \
    file://ssh-firstboot.service \
    file://ssh-firstboot.sh \
    file://authorized_keys \
"

inherit systemd

SYSTEMD_SERVICE:${PN} = "ssh-firstboot.service"

do_install() {
    install -d ${D}${systemd_system_unitdir}
    install -m 0644 ${WORKDIR}/ssh-firstboot.service \
        ${D}${systemd_system_unitdir}

    install -d ${D}${bindir}
    install -m 0755 ${WORKDIR}/ssh-firstboot.sh \
        ${D}${bindir}

    install -d ${D}/etc/ssh
    install -m 0644 ${WORKDIR}/authorized_keys \
        ${D}/etc/ssh/authorized_keys.firstboot
}

FILES:${PN} += " \
    ${systemd_system_unitdir}/ssh-firstboot.service \
    ${bindir}/ssh-firstboot.sh \
    /etc/ssh/authorized_keys.firstboot \
"
