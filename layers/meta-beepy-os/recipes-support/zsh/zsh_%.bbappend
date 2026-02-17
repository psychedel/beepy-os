# Beepy ZSH customization

FILESEXTRAPATHS:prepend := "${THISDIR}/files:"

SRC_URI += " \
    file://zshrc.beepy \
    file://zprofile.beepy \
"

# Плагины
#RDEPENDS:${PN} += " \
#    zsh-syntax-highlighting \
#    zsh-autosuggestions \
#"

do_install:append() {
    # global default zshrc (для всех пользователей)
    install -d ${D}${sysconfdir}/zsh
    install -m 0644 ${UNPACKDIR}/zshrc.beepy \
        ${D}${sysconfdir}/zsh/zshrc

    install -m 0644 ${UNPACKDIR}/zprofile.beepy \
        ${D}${sysconfdir}/zsh/zprofile
}

FILES:${PN} += " \
    ${sysconfdir}/zsh/zshrc \
    ${sysconfdir}/zsh/zprofile \
"
