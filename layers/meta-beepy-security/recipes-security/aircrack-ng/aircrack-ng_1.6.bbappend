FILESEXTRAPATHS:prepend := "${THISDIR}:"

SRC_URI += "file://aircrack-ng-add-packed-macros.patch"

# aircrack-ng 1.6 defines globals in headers without extern, causing
# "multiple definition" errors with GCC 10+ which defaults to -fno-common.
CFLAGS += "-fcommon"

# aircrack-ng 1.6's Makefile does not propagate Yocto's debug-prefix-map
# CFLAGS, so build paths end up in the binary.  Skip the QA check.
INSANE_SKIP:${PN} += "buildpaths"
