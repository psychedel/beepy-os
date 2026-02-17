FILESEXTRAPATHS:prepend := "${THISDIR}/files:"

SRC_URI += " \
    file://style.css \
    file://config.jsonc \
    file://custom-network.sh \
"

do_install:append() {
    install -d ${D}${sysconfdir}/xdg/waybar

    install -m 0644 ${UNPACKDIR}/config.jsonc \
        ${D}${sysconfdir}/xdg/waybar/config.jsonc

    install -m 0644 ${UNPACKDIR}/style.css \
        ${D}${sysconfdir}/xdg/waybar/style.css
    
    # custom network script
    install -d ${D}${bindir}
    install -m 0755 ${UNPACKDIR}/custom-network.sh \
        ${D}${bindir}/custom-network.sh
}

FILES:${PN} += " \
    ${sysconfdir}/xdg/waybar/config.jsonc \
    ${sysconfdir}/xdg/waybar/style.css \
    ${bindir}/custom-network.sh \
"
