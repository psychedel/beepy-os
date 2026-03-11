SUMMARY = "Wordlists for WPA/WPA2 handshake cracking and network auditing"
DESCRIPTION = "Installs focused password lists for aircrack-ng, wifite and hashcat. \
Includes WPA-specific dictionaries and common credential lists. \
Optimised for Beepy: no multi-hundred-MB dumps. \
All files land under /usr/share/wordlists/."
HOMEPAGE = "https://github.com/danielmiessler/SecLists"
LICENSE = "MIT"
LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/MIT;md5=0835ade698e0bcf8506ecda2f7b4f302"

SRCREV = "${AUTOREV}"
PV = "git"

SRC_URI = "git://github.com/danielmiessler/SecLists.git;branch=master;protocol=https"

S = "${WORKDIR}/git"

inherit allarch

do_install() {
    install -d ${D}${datadir}/wordlists

    # --- WPA/WPA2 dedicated lists (plain text, one password per line) ---
    # Used directly by: aircrack-ng -w, wifite --dict, hashcat -a 0
    install -m 0644 \
        ${S}/Passwords/WiFi-WPA/probable-v2-wpa-top4800.txt \
        ${D}${datadir}/wordlists/wpa-top4800.txt

    install -m 0644 \
        ${S}/Passwords/WiFi-WPA/probable-v2-wpa-top447.txt \
        ${D}${datadir}/wordlists/wpa-top447.txt

    # --- Common passwords (useful for WPA SSIDs using real words) ---
    install -m 0644 \
        ${S}/Passwords/Common-Credentials/darkweb2017_top-10000.txt \
        ${D}${datadir}/wordlists/top-10000.txt

    install -m 0644 \
        ${S}/Passwords/Common-Credentials/darkweb2017_top-1000.txt \
        ${D}${datadir}/wordlists/top-1000.txt

    # Modern top passwords (small, for quick first-pass check)
    install -m 0644 \
        ${S}/Passwords/Common-Credentials/2025-199_most_used_passwords.txt \
        ${D}${datadir}/wordlists/2025-top199.txt

    # --- Symlink: wifite and aircrack-ng auto-detect this name ---
    ln -sf wpa-top4800.txt ${D}${datadir}/wordlists/password.lst
}

FILES:${PN} = "${datadir}/wordlists"
