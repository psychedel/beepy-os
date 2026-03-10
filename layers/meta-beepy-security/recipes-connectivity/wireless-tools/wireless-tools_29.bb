SUMMARY = "Tools for manipulating Linux Wireless Extensions"
DESCRIPTION = "Wireless Tools is a set of tools allowing manipulation of the \
Wireless Extensions. They use a Linux kernel driver interface to support the \
configuration of wireless network interface cards."
HOMEPAGE = "https://hewlettpackard.github.io/wireless-tools/"
SECTION = "net"
LICENSE = "GPL-2.0-only"
LIC_FILES_CHKSUM = "file://COPYING;md5=94d55d512a9ba36caa9b7df079bae19f"

SRC_URI = "https://hewlettpackard.github.io/wireless-tools/wireless_tools.${PV}.tar.gz \
           file://ldflags.patch"

SRC_URI[md5sum] = "e06c222e186f7cc013fd272d023710cb"
SRC_URI[sha256sum] = "6fb80935fe208538131ce2c4178221bab1078a1656306bce8909c19887e2e5a1"

S = "${WORKDIR}/wireless_tools.${PV}"

EXTRA_OEMAKE = "\
    'CC=${CC}' \
    'AR=${AR}' \
    'RANLIB=${RANLIB}' \
    'LDCONFIG=true' \
"

do_compile() {
    oe_runmake
}

do_install() {
    oe_runmake install \
        INSTALL_DIR="${D}${bindir}" \
        INSTALL_LIB="${D}${libdir}" \
        INSTALL_INC="${D}${includedir}" \
        INSTALL_MAN="${D}${mandir}" \
        LDCONFIG=true
}

FILES:${PN} = "${bindir}/iwconfig ${bindir}/iwlist ${bindir}/iwspy ${bindir}/iwpriv ${bindir}/iwevent ${bindir}/iwgetid ${bindir}/ifrename ${libdir}/libiw.so.*"
FILES:${PN}-dev = "${includedir} ${libdir}/libiw.so"
FILES:${PN}-staticdev = "${libdir}/libiw.a"
