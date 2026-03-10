SUMMARY = "DOSBox-X emulator"
HOMEPAGE = "https://dosbox-x.com"
LICENSE = "GPL-2.0-only"

LIC_FILES_CHKSUM = "file://COPYING;md5=13df4b3611f08fada0e7fa65465a92cc"

SRCREV = "${AUTOREV}"

SRC_URI = "\
    git://github.com/joncampbell123/dosbox-x.git;branch=master;protocol=https \
    file://dosbox.conf \
    file://0001-fix-null-window-segfault-wayland.patch \
"

S = "${WORKDIR}/git"

inherit autotools pkgconfig

PACKAGECONFIG ??= "opengl"

PACKAGECONFIG[opengl] = "--enable-opengl,--disable-opengl,virtual/egl virtual/libgles2"

DEPENDS = "\
    libsdl2 \
    libpng \
    zlib \
    alsa-lib \
    ${@bb.utils.contains('PACKAGECONFIG','opengl','virtual/egl virtual/libgles2','',d)} \
"

EXTRA_OECONF = "\
    --enable-sdl2 \
    --disable-x11 \
"

do_install:prepend() {
    if [ ! -f ${S}/contrib/linux/com.dosbox_x.DOSBox-X.metainfo.xml ]; then
        sed -i '/com.dosbox_x.DOSBox-X.metainfo.xml/d' ${B}/Makefile
    fi
}

do_install:append() {
    install -d ${D}${sysconfdir}/dosbox
    install -m 0644 ${UNPACKDIR}/dosbox.conf \
        ${D}${sysconfdir}/dosbox/dosbox.conf
}

FILES:${PN} += "\
    ${datadir}/metainfo \
    ${datadir}/icons \
    ${datadir}/bash-completion \
"
