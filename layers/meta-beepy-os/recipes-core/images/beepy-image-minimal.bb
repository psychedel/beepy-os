DESCRIPTION = "Beepy minimal image"
LICENSE = "MIT"

require recipes-core/images/base-minimal.bb


IMAGE_INSTALL += "\
    kernel-modules \
    linux-firmware \
    packagegroup-beepy \
    packagegroup-beepy-network \
    packagegroup-beepy-security \
"

KERNEL_DEVICETREE:append = " overlays/sharp-drm.dtbo"
KERNEL_DEVICETREE:append = " overlays/sharp-buttons-overlay.dtbo"
KERNEL_DEVICETREE:append = " overlays/beepy-kbd.dtbo"

