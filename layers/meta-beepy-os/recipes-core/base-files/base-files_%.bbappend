FILESEXTRAPATHS:prepend := "${THISDIR}/files:"

SRC_URI:append = " \
    file://beepy-overlay.sh \
    file://beepy-overlay.service \
    file://fstab \
    file://00-prompt.sh \
    file://10-welcome.sh \
    file://cheatsheet.md \
"

#do_install:append:colorberry-rpi() {
#
#    if [ ! -f "${S}/beepy-overlay.sh" ] || [ ! -f "${S}/beepy-overlay.service" ]; then
#        bbfatal "beepy-overlay files missing in S=${S}"
#    fi
#
#    install -d ${D}${bindir}
#    install -m 0755 ${S}/beepy-overlay.sh \
#        ${D}${bindir}/beepy-overlay.sh
#
#    if ${@bb.utils.contains('DISTRO_FEATURES', 'systemd', 'true', 'false', d)}; then
#        install -d ${D}${systemd_system_unitdir}
#        install -m 0644 ${S}/beepy-overlay.service \
#            ${D}${systemd_system_unitdir}/beepy-overlay.service
#
#        install -d ${D}${systemd_system_unitdir}/local-fs.target.wants
#        ln -sf ../beepy-overlay.service \
#            ${D}${systemd_system_unitdir}/local-fs.target.wants/beepy-overlay.service
#    fi
#}


do_install:append() {
    install -d ${D}${sysconfdir}
    install -m 0644 ${UNPACKDIR}/fstab ${D}${sysconfdir}/fstab

    install -d ${D}${sysconfdir}/profile.d
    install -m 0644 ${UNPACKDIR}/00-prompt.sh ${D}${sysconfdir}/profile.d/00-prompt.sh
    install -m 0755 ${UNPACKDIR}/10-welcome.sh ${D}${sysconfdir}/profile.d/10-welcome.sh

    install -m 0644 ${UNPACKDIR}/cheatsheet.md ${D}${sysconfdir}/cheatsheet.md
}
