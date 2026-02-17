SUMMARY = "DOSBox Staging - modern DOS emulator (SDL2)"
HOMEPAGE = "https://dosbox-staging.github.io/"
LICENSE = "GPL-2.0-only"
LIC_FILES_CHKSUM = "file://LICENSE;md5=8a0dfbe41d73dc62b4c888133578c0ee"

SRC_URI = " \
    git://github.com/dosbox-staging/dosbox-staging.git;protocol=https;nobranch=1;name=default \
    git://github.com/berndporr/iir1.git;protocol=https;nobranch=1;destsuffix=git/subprojects/iir1-1.9.3;name=iir \
    file://iir-meson \
"

SRCREV_FORMAT = "default_iir"
SRCREV_default = "f8c24f87d7fb0f41c2b7ef2a1aa97d16a52206be"
SRCREV_iir = "f5eaccc87c437d7ca3d050bdfe0783523dbb9d0e"

S = "${WORKDIR}/git"

DEPENDS = " \
    libsdl2 \
    libsdl2-net \
    zlib \
    libpng \
    speexdsp \
    opusfile \
    alsa-lib \
"

inherit meson pkgconfig

do_configure:prepend() {
    # Overlay meson build files onto iir1 git source
    cp -r ${WORKDIR}/sources-unpack/iir-meson/* ${S}/subprojects/iir1-1.9.3/
}

FILES:${PN} += " \
    ${datadir}/icons \
    ${datadir}/metainfo \
    ${datadir}/licenses \
"

EXTRA_OEMESON = " \
    -Duse_opengl=false \
    -Duse_fluidsynth=false \
    -Duse_mt32emu=false \
    -Duse_slirp=false \
    -Duse_xinput2=false \
    -Dtracy=false \
    -Dunit_tests=disabled \
"
