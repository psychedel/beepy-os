SUMMARY = "Fix nexmon BCM43430 radiotap headers in pcap files"
DESCRIPTION = "Rewrites malformed radiotap headers produced by nexmon firmware \
so that aircrack-ng, aireplay-ng and wireshark can parse the frames correctly."
LICENSE = "CLOSED"

FILESEXTRAPATHS:prepend := "${THISDIR}/files:"

SRC_URI = "file://fixradiotap.c"

do_compile() {
    ${CC} ${CFLAGS} ${LDFLAGS} -o fixradiotap ${UNPACKDIR}/fixradiotap.c
}

do_install() {
    install -d ${D}${bindir}
    install -m 0755 fixradiotap ${D}${bindir}/fixradiotap
}

FILES:${PN} = "${bindir}/fixradiotap"

INSANE_SKIP:${PN}-dbg = "buildpaths"
