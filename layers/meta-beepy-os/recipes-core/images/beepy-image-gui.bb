require recipes-core/images/beepy-image-minimal.bb

#IMAGE_INSTALL:append = " networkmanager "
#IMAGE_INSTALL:remove = " wpa-supplicant "

SYSTEMD_AUTO_ENABLE:pn-networkmanager = "enable"

IMAGE_INSTALL:append = " \
    packagegroup-beepy-gui \
    packagegroup-beepy-games \
    glibc-binary-localedata-en-us \
    glibc-gconv \
    glibc-utils \
    libinput \
    udev \
    mtdev \
    wayland \
    wayland-protocols \
    wlroots \
    seatd \
    wlr-randr \
    grim \
    slurp \
    xkeyboard-config \
    \
    data-grow \
    beepy-menu \
"
