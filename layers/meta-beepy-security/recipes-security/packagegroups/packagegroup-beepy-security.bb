SUMMARY = "Beepy security and pentesting tools"
LICENSE = "MIT"

inherit packagegroup

RDEPENDS:${PN} = "\
    beepy-net-menu \
    aircrack-ng \
    nmap \
    tshark \
    netsniff-ng \
    ettercap \
    hostapd \
    tcpdump \
    netcat-openbsd \
    socat \
    bettercap \
    wifite \
    wordlists \
"