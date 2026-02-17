FILESEXTRAPATHS:prepend := "${THISDIR}/${PN}:"

#SRC_URI += "file://0001-handle-xdg-toplevel-constrained-states.patch"

SRC_URI += " \
    file://0001-handle-xdg-toplevel-constrained-states.patch \
    file://foot.ini.beepy \
    file://00-prompt.sh \
"

do_install:append() {
    # system-wide foot config (XDG default)
    install -d ${D}${sysconfdir}/xdg/foot
    install -m 0644 ${UNPACKDIR}/foot.ini.beepy \
        ${D}${sysconfdir}/xdg/foot/foot.ini
    
    # bash prompt (login shells)
    install -d ${D}${sysconfdir}/profile.d
    install -m 0644 ${UNPACKDIR}/00-prompt.sh \
        ${D}${sysconfdir}/profile.d/00-prompt.sh
}

FILES:${PN} += " \
    ${sysconfdir}/xdg/foot/foot.ini \
    ${sysconfdir}/profile.d/00-prompt.sh \
"
