inherit module

SUMMARY = "JDI DRM kernel driver for Raspberry Pi"
DESCRIPTION = "Out-of-tree DRM kernel module for JDI displays (SPI) on Raspberry Pi"
HOMEPAGE = "https://github.com/hyphenlee/jdi-drm-rpi"

LICENSE = "CLOSED"

PACKAGE_ARCH = "${MACHINE_ARCH}"

FILESEXTRAPATHS:prepend := "${THISDIR}/files:"

#SRC_URI = "\
#    git://github.com/hyphenlee/jdi-drm-rpi.git;protocol=https;branch=main \
#    file://Makefile.yocto \
#"

SRC_URI = "\
    git://github.com/pahomov-and/jdi-drm-rpi.git;protocol=https;branch=beepy-os \
    file://Makefile.yocto \
"


#SRCREV = "a6e12e7323eff634997091aeb82763b11da0d52e"
SRCREV = "${AUTOREV}"

S = "${WORKDIR}/git/raspberry-src"

DEPENDS += "virtual/kernel dtc-native"

KERNEL_MODULE_AUTOLOAD += "sharp-drm"
#do_install[noexec] = "1"

do_image_wic[depends] += "jdi-drm-rpi:do_deploy"

do_preconfigure() {
    cp -f ${UNPACKDIR}/Makefile.yocto ${S}/Makefile
}
addtask preconfigure before do_configure after do_patch

#do_compile() {
#    oe_runmake \
#        all \
#        DTC=${STAGING_BINDIR_NATIVE}/dtc \
#        KERNEL_SRC=${STAGING_KERNEL_DIR} \
#        KERNEL_BUILD_DIR=${STAGING_KERNEL_BUILDDIR}
#}

#do_deploy() {
#    # kernel module
#    install -d ${D}${nonarch_base_libdir}/modules/${KERNEL_VERSION}/extra
#    install -m 0644 ${S}/sharp-drm.ko ${D}${nonarch_base_libdir}/modules/${KERNEL_VERSION}/extra/
#
#    install -d ${DEPLOY_DIR_IMAGE}
#    install -m 0644 ${S}/sharp-drm.dtbo ${DEPLOY_DIR_IMAGE}/sharp-drm.dtbo
#}
#addtask deploy after do_compile before do_build


do_install() {
    install -d ${D}${nonarch_base_libdir}/modules/${KERNEL_VERSION}/extra
    install -m 0644 ${B}/sharp-drm.ko ${D}${nonarch_base_libdir}/modules/${KERNEL_VERSION}/extra/
}

do_deploy() {
    install -d ${DEPLOY_DIR_IMAGE}
    install -m 0644 ${S}/sharp-drm.dtbo  ${DEPLOY_DIR_IMAGE}/sharp-drm.dtbo
}
addtask deploy after do_compile

#FILES:${PN} += "\
#    ${nonarch_base_libdir}/modules/${KERNEL_VERSION}/extra/sharp-drm.ko \
#"
