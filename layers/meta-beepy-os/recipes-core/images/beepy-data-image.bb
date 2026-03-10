SUMMARY = "Pre-seeded /data partition image for Beepy"
DESCRIPTION = "Creates the filesystem that will be flashed into the /data partition via wic."
LICENSE = "MIT"
LIC_FILES_CHKSUM = "file://${COREBASE}/meta/files/common-licenses/MIT;md5=3da9cfbcb788c80a0384361b4de20420"

inherit core-image

FILESEXTRAPATHS:prepend := "${THISDIR}/beepy-data-image:"
SRC_URI += "file://README-data.txt"

# We only need an ext4 image and keep it reasonably small, the wic partition
# will later expand it to the final size.
IMAGE_FSTYPES = "ext4"
IMAGE_FEATURES = ""
IMAGE_INSTALL = ""
IMAGE_ROOTFS_SIZE = "65536"

ROOTFS_POSTPROCESS_COMMAND += "seed_beepy_data_partition; "

seed_beepy_data_partition() {
    install -d ${IMAGE_ROOTFS}/config
    install -d ${IMAGE_ROOTFS}/roms/dos
    install -d ${IMAGE_ROOTFS}/roms/dos/samples
    install -d ${IMAGE_ROOTFS}/import
    install -m 0644 ${UNPACKDIR}/README-data.txt ${IMAGE_ROOTFS}/README.txt
}
