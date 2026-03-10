SUMMARY = "Swiss-army knife for wireless, Bluetooth, and Ethernet reconnaissance/attacks"
DESCRIPTION = "Bettercap provides a modular MITM framework with caplets, UI, and automation \
for network security assessments."
HOMEPAGE = "https://www.bettercap.org/"
LICENSE = "GPL-3.0-only"
LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/GPL-3.0-only;md5=c79ff39f19dfec6d293b95dea7b07891"

PV = "git"

# No destsuffix: git clones straight to ${WORKDIR}/git, which is S.
# bettercap is a Go modules project (go.mod at repo root), not GOPATH-style.
SRC_URI = "git://github.com/bettercap/bettercap.git;branch=master;protocol=https"
SRCREV = "${AUTOREV}"

GO_IMPORT = "github.com/bettercap/bettercap"
GO_INSTALL = "${GO_IMPORT}"

inherit go

DEPENDS += "\
    libpcap \
    libusb1 \
    libnetfilter-queue \
    pkgconfig-native \
"

# S is the module root (contains go.mod).
S = "${WORKDIR}/git"

# go_do_configure creates ${B}/src -> ${S}/src which doesn't exist for a
# modules project.  Create a proper GOPATH symlink instead so the module
# resolver can find the source at ${GOPATH}/src/${GO_IMPORT}.
do_configure() {
    mkdir -p ${B}/src/$(dirname ${GO_IMPORT})
    ln -snf ${S} ${B}/src/${GO_IMPORT}
}

# Go's module cache files are read-only by design.  The go.bbclass sets
# do_compile[cleandirs] = "${B}/bin ${B}/pkg" which tries rm -rf ${B}/pkg —
# that fails on the read-only module cache.  Redirect the cache out of ${B}.
export GOMODCACHE = "${WORKDIR}/go-module-cache"

# gousb uses "#cgo pkg-config: libusb-1.0" so CGO needs pkg-config pointed at
# the target sysroot.  Use the native pkg-config binary (from pkgconfig-native)
# with PKG_CONFIG_LIBDIR overriding the search path to the target .pc files
# and PKG_CONFIG_SYSROOT_DIR rewriting -I/-L prefixes for cross-compilation.
export PKG_CONFIG = "${STAGING_BINDIR_NATIVE}/pkg-config"
export PKG_CONFIG_LIBDIR = "${STAGING_LIBDIR}/pkgconfig:${STAGING_DATADIR}/pkgconfig"
export PKG_CONFIG_SYSROOT_DIR = "${STAGING_DIR_HOST}"

# Run 'go build' from the module root so Go module mode can find go.mod.
# Using 'go build -o' rather than 'go install' gives an explicit output path
# and surfaces linker errors that 'go install' swallows silently.
do_compile() {
    export GOPATH="${B}"
    export GOMODCACHE="${WORKDIR}/go-module-cache"
    export TMPDIR="${GOTMPDIR}"
    export PKG_CONFIG="${STAGING_BINDIR_NATIVE}/pkg-config"
    export PKG_CONFIG_LIBDIR="${STAGING_LIBDIR}/pkgconfig:${STAGING_DATADIR}/pkgconfig"
    export PKG_CONFIG_SYSROOT_DIR="${STAGING_DIR_HOST}"
    mkdir -p ${B}/${GO_BUILD_BINDIR}
    cd ${S}
    ${GO} build ${GOBUILDFLAGS} -o ${B}/${GO_BUILD_BINDIR}/bettercap . 2>&1
}

# Go module cache files are read-only by design; chmod before do_rm_work
# tries to delete them, otherwise the post-build cleanup fails.
do_rm_work:prepend() {
    chmod -R u+w "${WORKDIR}/go-module-cache" || true
}

# go_do_install expects ${S}/src/${GO_IMPORT} (GOPATH layout) which doesn't
# exist.  Install the binary and runtime data directly.
do_install() {
    install -d ${D}${bindir}
    install -m 0755 ${B}/${GO_BUILD_BINDIR}/bettercap ${D}${bindir}/

    install -d ${D}${datadir}/bettercap
    for item in bettercap.rc caplets modules ui; do
        if [ -e ${S}/${item} ]; then
            cp -r ${S}/${item} ${D}${datadir}/bettercap/
        fi
    done
}

FILES:${PN} += "${datadir}/bettercap"

RDEPENDS:${PN} += "\
    bash \
    libpcap \
    libusb1 \
    libnetfilter-queue \
    ca-certificates \
    iw \
    wireless-tools \
"
