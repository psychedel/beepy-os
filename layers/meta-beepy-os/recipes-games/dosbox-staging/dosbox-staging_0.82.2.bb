SUMMARY = "DOSBox Staging - modern DOS emulator (SDL2)"
HOMEPAGE = "https://dosbox-staging.github.io/"
LICENSE = "GPL-2.0-only"
LIC_FILES_CHKSUM = "file://LICENSE;md5=06efcde0a42b88585abb550cf63786ea"

SRC_URI = " \
    git://github.com/dosbox-staging/dosbox-staging.git;protocol=https;nobranch=1;name=default \
    git://github.com/berndporr/iir1.git;protocol=https;nobranch=1;destsuffix=git/subprojects/iir1-1.9.3;name=iir \
    file://iir-meson \
    file://dosbox-staging.conf \
"

SRCREV_FORMAT = "default_iir"
SRCREV_default = "9fadecb0a1b22aad60e3ca858c1388a3dc0f9d97"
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

do_install:append() {
    install -d ${D}/data/config
    install -m 0644 ${UNPACKDIR}/dosbox-staging.conf \
        ${D}/data/config/dosbox-staging.conf
}

FILES:${PN} += " \
    ${datadir}/icons \
    ${datadir}/metainfo \
    ${datadir}/licenses \
    /data/config/dosbox-staging.conf \
"

EXTRA_OEMESON = " \
    -Duse_opengl=false \
    -Duse_fluidsynth=false \
    -Duse_mt32emu=false \
    -Duse_slirp=false \
    -Duse_xinput2=false \
    -Dunit_tests=disabled \
"
