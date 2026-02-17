SUMMARY = "Beepy network stack"
LICENSE = "MIT"

inherit packagegroup

# TODO
# aircrack-ng
# kernel-module-mt76-usb 
# kernel-module-usbnet
# kernel-module-r8152

#    kernel-module-mt76-usb
#    kernel-module-mt76
#    kernel-module-cdc-ether

PACKAGE_ARCH = "${MACHINE_ARCH}"

RDEPENDS:${PN} = "\
    networkmanager \
    networkmanager-nmcli \
    wpa-supplicant \
    iw \
    iproute2 \
    ethtool \
    wireless-regdb \
    linux-firmware \
"
