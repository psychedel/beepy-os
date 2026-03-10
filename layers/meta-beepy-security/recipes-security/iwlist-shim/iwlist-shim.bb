SUMMARY = "Minimal iwlist shim using iw"
DESCRIPTION = "Provides an /usr/bin/iwlist wrapper backed by 'iw' so that \
tools like bettercap that require iwlist for channel enumeration work \
without the full wireless-tools package."
LICENSE = "MIT"
LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/MIT;md5=0835ade698e0bcf8506ecda2f7b4f302"

SRC_URI = "file://iwlist"

do_compile[noexec] = "1"

do_install() {
    install -d ${D}${bindir}
    install -m 0755 ${UNPACKDIR}/iwlist ${D}${bindir}/iwlist
}

RDEPENDS:${PN} = "iw"
