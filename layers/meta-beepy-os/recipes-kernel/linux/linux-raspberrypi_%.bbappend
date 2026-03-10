FILESEXTRAPATHS:prepend := "${THISDIR}:"

SRC_URI += " \
            file://usb-net.cfg \
            file://spi.cfg \
            file://gpio-keys.cfg \
            file://brcmfmac-disable-4way-handshake-offload.patch \
            file://brcmfmac-nexmon-monitor-6.6.patch \
            file://brcmfmac-nexmon-arphrd-monitor-fix.patch \
            file://brcmfmac-nexmon-radiotap-rxfix.patch \
            file://brcmfmac-nexmon-mon-tx-carrier.patch \
"
