SUMMARY = "Beepy base package group"
LICENSE = "MIT"

inherit packagegroup

#PACKAGE_ARCH:forcevariable = "${MACHINE_ARCH}"
#    beepy-wifi-provision
#    wpa-supplicant

PACKAGE_ARCH = "${MACHINE_ARCH}"

RDEPENDS:${PN} = "\
    systemd \
    evtest \
    glibc-locales \
    glibc-locale-base-en-us \
    fontconfig \
    fontconfig-utils \
    terminus-font \
    data-grow \
    beepy-menu \
"

 
RDEPENDS:${PN}:colorberry-rpi += "\
    jdi-drm-rpi \
    jdi-drm-rpi-key \
    beepy-kbd \
    alsa-lib \
    alsa-utils \
    libxkbcommon \
    libdrm \
"
