SUMMARY = "Automated wireless auditing wrapper"
DESCRIPTION = "Wifite orchestrates common Wi-Fi attack tools (aircrack-ng, reaver, bully, etc.) \
to simplify capture and cracking workflows."
HOMEPAGE = "https://github.com/derv82/wifite2"
LICENSE = "GPL-2.0-only"
LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/GPL-2.0-only;md5=801f80980d171dd6425610833a22dbe6"

PV = "git"
SRC_URI = "git://github.com/derv82/wifite2.git;branch=master;protocol=https"
SRCREV = "${AUTOREV}"

S = "${WORKDIR}/git"

inherit python3native

RDEPENDS:${PN} = "\
    python3 \
    python3-logging \
    python3-scapy \
    aircrack-ng \
    tshark \
    iw \
    wireless-tools \
"

do_install() {
    # Install the wifite Python package to site-packages so that
    # 'from wifite import __main__' resolves correctly at runtime.
    install -d ${D}${PYTHON_SITEPACKAGES_DIR}
    cp -r ${S}/wifite ${D}${PYTHON_SITEPACKAGES_DIR}/
    # Remove build-time __pycache__ to avoid TMPDIR references in .pyc files
    find ${D}${PYTHON_SITEPACKAGES_DIR}/wifite -name '__pycache__' -type d \
        -exec rm -rf {} + 2>/dev/null || true
    find ${D}${PYTHON_SITEPACKAGES_DIR}/wifite -name '*.pyc' -delete 2>/dev/null || true

    # Create the entry-point script.
    # Newer wifite2 has no standalone wifite.py; the package is run via __main__.
    install -d ${D}${bindir}
    if [ -f ${S}/Wifite.py ]; then
        install -m 0755 ${S}/Wifite.py ${D}${bindir}/wifite
        sed -i '1s|^#!.*|#!/usr/bin/env python3|' ${D}${bindir}/wifite
    elif [ -f ${S}/wifite.py ]; then
        install -m 0755 ${S}/wifite.py ${D}${bindir}/wifite
        sed -i '1s|^#!.*|#!/usr/bin/env python3|' ${D}${bindir}/wifite
    else
        # No standalone entry point — generate a minimal launcher
        printf '#!/usr/bin/env python3\nimport sys\nfrom wifite import __main__\n' \
            > ${D}${bindir}/wifite
        chmod 0755 ${D}${bindir}/wifite
    fi
}

FILES:${PN} += "${PYTHON_SITEPACKAGES_DIR}/wifite"
