SUMMARY = "Classic DOS emulator"
DESCRIPTION = "DOSBox is a DOS-emulator that uses the SDL library"
HOMEPAGE = "https://www.dosbox.com/"
LICENSE = "GPL-2.0-only"
LIC_FILES_CHKSUM = "file://COPYING;md5=94d55d512a9ba36caa9b7df079bae19f"


SRC_URI = "https://sourceforge.net/projects/dosbox/files/dosbox/${PV}/dosbox-${PV}.tar.gz \
            file://0001-use-pkgconfig-to-find-sdl.patch \
"

SRC_URI[sha256sum] = "c0d13dd7ed2ed363b68de615475781e891cd582e8162b5c3669137502222260a"

S = "${UNPACKDIR}/dosbox-${PV}"

#DEPENDS = "libsdl2"
DEPENDS = "libsdl libsdl-net libpng"

inherit autotools pkgconfig

PV = "0.74-3"


PACKAGECONFIG ??= "${@bb.utils.filter('DISTRO_FEATURES', 'opengl', d)}"
PACKAGECONFIG[opengl] = "--enable-opengl,--disable-opengl,virtual/libgl libglu"

PACKAGECONFIG ??= ""

FILES:${PN} += "${datadir}"
