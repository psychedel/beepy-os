SUMMARY = "Nexmon monitor mode control utility for BCM43430A1"
DESCRIPTION = "Sends WLC_SET_MONITOR ioctls to the nexmon-patched brcmfmac \
               driver via NETLINK_USER (family 31). Required to activate \
               radiotap frame capture after loading the nexmon firmware."
LICENSE = "CLOSED"

SRC_URI = "file://nexutil.c;subdir=nexutil-src"

S = "${WORKDIR}/nexutil-src"

do_compile() {
    ${CC} ${CFLAGS} ${LDFLAGS} -o nexutil nexutil.c
}

do_install() {
    install -d ${D}${bindir}
    install -m 0755 nexutil ${D}${bindir}/nexutil
}

FILES:${PN} = "${bindir}/nexutil"
