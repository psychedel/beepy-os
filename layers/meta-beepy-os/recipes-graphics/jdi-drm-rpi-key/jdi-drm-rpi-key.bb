SUMMARY = "JDI Sharp buttons support"
DESCRIPTION = "GPIO buttons DT overlay and backlight handler"
HOMEPAGE = "https://github.com/hyphenlee/jdi-drm-rpi"

LICENSE = "CLOSED"
PACKAGE_ARCH = "${MACHINE_ARCH}"

inherit systemd

FILESEXTRAPATHS:prepend := "${THISDIR}/files:"

SRC_URI = "\
    file://sharp-buttons-overlay.dts \
    file://sharp-backlight.sh \
    file://sharp-buttons.sh \
    file://sharp-button.service \
    file://sharp-buttons.path \
"

DEPENDS += "dtc-native"
RDEPENDS:${PN} += "jdi-drm-rpi evtest systemd"

do_configure[noexec] = "1"

addtask deploy after do_compile

do_compile:append:colorberry-rpi() {
    ${STAGING_BINDIR_NATIVE}/dtc \
        -@ -I dts -O dtb \
        -o ${B}/sharp-buttons-overlay.dtbo \
        ${WORKDIR}/sources-unpack/sharp-buttons-overlay.dts
}

do_install:append:colorberry-rpi() {
    install -d ${D}${bindir}
    install -m 0755 ${WORKDIR}/sources-unpack/sharp-backlight.sh ${D}${bindir}/
    install -m 0755 ${WORKDIR}/sources-unpack/sharp-buttons.sh ${D}${bindir}/

    install -d ${D}${systemd_system_unitdir}
    install -m 0644 ${WORKDIR}/sources-unpack/sharp-button.service \
        ${D}${systemd_system_unitdir}/
    install -m 0644 ${WORKDIR}/sources-unpack/sharp-buttons.path \
        ${D}${systemd_system_unitdir}/
}

do_deploy() {
    install -d ${DEPLOY_DIR_IMAGE}
    install -m 0644 ${B}/sharp-buttons-overlay.dtbo \
        ${DEPLOY_DIR_IMAGE}/sharp-buttons-overlay.dtbo
}

FILES:${PN} += "\
    ${bindir}/sharp-backlight.sh \
    ${bindir}/sharp-buttons.sh \
    ${systemd_system_unitdir}/sharp-button.service \
    ${systemd_system_unitdir}/sharp-buttons.path \
"

SYSTEMD_SERVICE:${PN} = "sharp-buttons.path sharp-button.service"
SYSTEMD_AUTO_ENABLE:${PN} = "enable"
