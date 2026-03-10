SUMMARY = "Beepy games stack"

inherit packagegroup features_check

PACKAGE_ARCH = "${MACHINE_ARCH}"

RDEPENDS:${PN}  = "\
    dosbox-x \
    dosbox-staging \
    dosmenu \
"
