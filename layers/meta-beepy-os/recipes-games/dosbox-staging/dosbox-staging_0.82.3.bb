SUMMARY = "DOSBox Staging - modern continuation of DOSBox"
HOMEPAGE = "https://dosbox-staging.github.io/"
LICENSE = "GPL-2.0-only"
LIC_FILES_CHKSUM = "file://licenses/GPL-2.0.txt;md5=0597d53b8f2dba85c174c771eead1324"

PV = "0.82.3"

#SRC_URI = "git://github.com/dosbox-staging/dosbox-staging.git;protocol=https;branch=main;tag=v${PV}"
SRC_URI = "git://github.com/dosbox-staging/dosbox-staging.git;protocol=https;branch=main \
            file://0001-Fix-find_package-s.patch \
            file://dosbox-staging.conf"
SRCREV = "${AUTOREV}"

S = "${WORKDIR}/git"

inherit cmake pkgconfig


DEPENDS = "\
    asio \
    libx11 \
    iir \
    libsdl2 \
    libsdl2-image \
    alsa-lib \
    libpng \
    fluidsynth \
    speexdsp \
    zlib \
    virtual/libgles2 \
    virtual/egl \
    opusfile \
"

#     virtual/libgl 

# Disable tests and debugger for embedded build
EXTRA_OECMAKE += "\
    -DOPT_TESTS=OFF \
    -DOPT_DEBUGGER=OFF \
    -DOPT_HEAVY_DEBUGGER=OFF \
    -DOPT_SANITIZER=OFF \
    -DOPT_THREAD_SANITIZER=OFF \
    -DOPT_MT32EMU=OFF \
    -DUSE_SYSTEM_LIBS=ON \
    -DRESOURCE_COPY_PATH=/resources \
    -DCMAKE_BUILD_TYPE=Release \
"

# Fix RPATH for Yocto
EXTRA_OECMAKE += "\
    -DCMAKE_SKIP_RPATH=ON \
"

#EXTRA_OECMAKE += "\
#    -DOpenGL_GL_PREFERENCE=GLVND \
#    -DOPENGL_USE_EGL=ON \
#"

EXTRA_OECMAKE += "\
    -DCMAKE_FIND_ROOT_PATH=${STAGING_DIR_TARGET} \
    -DCMAKE_FIND_ROOT_PATH_MODE_PACKAGE=ONLY \
    -DCMAKE_FIND_ROOT_PATH_MODE_LIBRARY=ONLY \
    -DCMAKE_FIND_ROOT_PATH_MODE_INCLUDE=ONLY \
"


# fluid_synth_set_portamento_time_mode() was added to FluidSynth after v2.5.3
# (upstream PR #1656, Oct 2025). Remove the call so it builds against 2.3.4.
python do_patch:append() {
    import re, os
    fname = os.path.join(d.getVar('S'), 'src/midi/fluidsynth.cpp')
    with open(fname, 'r') as f:
        content = f.read()
    pattern = (
        r'\n[ \t]*// Always use XG/GS mode which emulates the concave curve specific to'
        r'.*?'
        r'FLUID_PORTAMENTO_TIME_MODE_XG_GS\);'
        r'\n'
    )
    new_content, n = re.subn(pattern, '\n', content, flags=re.DOTALL)
    if n == 0:
        bb.warn('portamento_time_mode block not found in fluidsynth.cpp; may not be needed')
    else:
        with open(fname, 'w') as f:
            f.write(new_content)
        bb.note('Removed fluid_synth_set_portamento_time_mode block from fluidsynth.cpp')
}

do_install:append() {
    install -d ${D}${sysconfdir}/dosbox-staging
    install -m 0644 ${UNPACKDIR}/dosbox-staging.conf \
        ${D}${sysconfdir}/dosbox-staging/dosbox-staging.conf
}

FILES:${PN} += "\
    ${datadir}/dosbox-staging \
    ${datadir}/metainfo \
    ${datadir}/icons \
    ${sysconfdir}/dosbox-staging \
"

RDEPENDS:${PN} += "\
    bash \
"
