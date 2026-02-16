inherit module

SUMMARY = "BeepBerry / Beepy keyboard kernel driver"
DESCRIPTION = "Out-of-tree keyboard driver with DT overlay and keymap for BeepBerry / Beepy"
HOMEPAGE = "https://github.com/pahomov-and/beepberry-keyboard-driver"

LICENSE = "CLOSED"

PACKAGE_ARCH = "${MACHINE_ARCH}"

FILESEXTRAPATHS:prepend := "${THISDIR}/files:"

SRC_URI = "\
    git://github.com/pahomov-and/beepberry-keyboard-driver.git;protocol=https;branch=beepy-os \
    file://Makefile.yocto \
    file://beepy \
"

SRCREV = "${AUTOREV}"

S = "${WORKDIR}/git"

DEPENDS += "virtual/kernel dtc-native"

KERNEL_MODULE_AUTOLOAD += "beepy-kbd"

do_image_wic[depends] += "jdi-drm-rpi:do_deploy"

do_preconfigure() {
    cp -f ${UNPACKDIR}/Makefile.yocto ${S}/Makefile
}
addtask preconfigure before do_configure after do_patch


do_install() {
    # kernel module
    install -d ${D}${nonarch_base_libdir}/modules/${KERNEL_VERSION}/extra
    install -m 0644 ${B}/beepy-kbd.ko \
        ${D}${nonarch_base_libdir}/modules/${KERNEL_VERSION}/extra/

    # keymap
    install -d ${D}${datadir}/kbd/keymaps
    install -m 0644 ${S}/beepy-kbd.map \
        ${D}${datadir}/kbd/keymaps/
    
    install -d ${D}/usr/share/X11/xkb/symbols
    install -m 0644 ${UNPACKDIR}/beepy \
        ${D}/usr/share/X11/xkb/symbols/beepy
}

do_deploy() {
    install -d ${DEPLOY_DIR_IMAGE}
    install -m 0644 ${S}/beepy-kbd.dtbo ${DEPLOY_DIR_IMAGE}/beepy-kbd.dtbo
}
addtask deploy after do_compile


FILES:${PN} += "\
    ${datadir}/kbd/keymaps/beepy-kbd.map \
    /usr/share/X11/xkb/symbols/beepy \
"
