RDEPENDS:${PN} += " python3-core"

do_install:append() {
    for f in ${D}${bindir}/*.py; do
        if [ -f "$f" ]; then
            sed -i '1s|^#!.*python$|#!/usr/bin/python3|' "$f"
        fi
    done
}
