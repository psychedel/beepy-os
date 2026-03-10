SUMMARY = "Beepy network stack"
LICENSE = "MIT"

inherit packagegroup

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
    dropbear \
    beepy-monitor-mode \
    kismet \
    bettercap \
    wifite \
    \
    tcpdump \
    mtr \
    traceroute \
    netcat-openbsd \
    nmap \
    fping \
    socat \
    iftop \
    iperf3 \
    bmon \
    netsniff-ng \
    curl \
    wget \
    net-tools \
    bind-utils \
    iputils \
"
