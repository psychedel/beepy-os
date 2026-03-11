DESCRIPTION = "Base minimal image"
LICENSE = "MIT"

inherit core-image extrausers

IMAGE_FSTYPES = "wic"

WKS_FILE = "beepy-sdimage.wks"
WKS_FILES_PATH = "${LAYERDIR}/wic"
WIC_CREATE_EXTRA_ARGS += "--no-fstab-update"
#do_image_wic[depends] += "beepy-data-image:do_image_complete"

# openssl passwd -6
# root:root
# beepy:beepy
EXTRA_USERS_PARAMS = "\
    groupadd -f render; \
    groupadd -f seat; \
    usermod -p '\$6\$5TYrQqfwNsb2scmp\$bbltWWRP9KMFockJaouD5SCCo53FEsFxKrz8/fYMvcgw3I5Yk/hOokn3xugnO9mbZxgIdGJPlYft30LEVL2QN/' root; \
    useradd -m -s /usr/bin/bash -G sudo,video,input,render,audio,seat -p '\$6\$anjTGRJqH6pigmLK\$9sGYyzQanR.cmUEQ6euTl9irAjjcETbMVG/JIGOMq6ryDJLjSBVTb0bWiBYX1D6JW1dFoEr.doDIcbKuEen3V/' beepy; \
"

IMAGE_FEATURES = ""
IMAGE_INSTALL = "\
    packagegroup-core-boot \
    ${CORE_IMAGE_EXTRA_INSTALL} \
    sudo \
"

IMAGE_LINGUAS = " "
