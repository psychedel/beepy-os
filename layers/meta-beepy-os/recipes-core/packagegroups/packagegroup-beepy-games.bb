SUMMARY = "Beepy games stack"

inherit packagegroup features_check

PACKAGE_ARCH = "${MACHINE_ARCH}"

#    dosbox
#    dosbox-x

RDEPENDS:${PN}  = "\
    dosbox-staging \
    dosmenu \
"
