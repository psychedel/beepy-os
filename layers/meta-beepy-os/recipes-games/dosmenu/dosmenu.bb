FILESEXTRAPATHS:prepend := "${THISDIR}/files:"

SUMMARY = "DOS menu launcher"
LICENSE = "CLOSED"


SRC_URI = "file://dosmenu.cpp"

DEPENDS = "libsdl2"
RDEPENDS:${PN} = "libsdl2"

#S = "${WORKDIR}"

inherit pkgconfig

do_compile() {
    ${CXX} ${CXXFLAGS} ${LDFLAGS} \
        -fdebug-prefix-map=${WORKDIR}=. \
        -fdebug-prefix-map=${TMPDIR}=. \
        ${UNPACKDIR}/dosmenu.cpp -o ${B}/dosmenu \
        $(pkg-config --cflags --libs sdl2)
}


do_install() {
    install -d ${D}${bindir}
    install -m 0755 ${B}/dosmenu ${D}${bindir}
}

