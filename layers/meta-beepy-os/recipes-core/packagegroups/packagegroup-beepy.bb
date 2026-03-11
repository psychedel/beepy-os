SUMMARY = "Beepy base package group"
LICENSE = "MIT"

inherit packagegroup

PACKAGE_ARCH:forcevariable = "${MACHINE_ARCH}"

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
    bettercap \
    wifite \
    \
    htop \
    nano \
    vim \
    tmux \
    screen \
    strace \
    lsof \
    tree \
    rsync \
    procps \
    util-linux \
    exfatprogs \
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
