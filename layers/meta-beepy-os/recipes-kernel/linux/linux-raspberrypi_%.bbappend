FILESEXTRAPATHS:prepend := "${THISDIR}:"

SRC_URI += " \
            file://usb-net.cfg \
            file://spi.cfg \
            file://gpio-keys.cfg \
            file://brcmfmac-disable-4way-handshake-offload.patch \
"
