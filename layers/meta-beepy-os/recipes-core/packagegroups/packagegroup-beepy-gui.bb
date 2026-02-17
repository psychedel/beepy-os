SUMMARY = "Beepy GUI stack"

inherit packagegroup features_check

REQUIRED_DISTRO_FEATURES = "wayland opengl pam"

PACKAGE_ARCH = "${MACHINE_ARCH}"

RDEPENDS:${PN}  = "\
    sway \
    swaync \
    swaylock \
    sway-contrib \
    foot \
    swaybg \
    dmenu-wayland \
    waybar \
    mako \
    wl-clipboard \
    glmark2 \
    kmscube \
    wpewebkit \
    cog \
    zsh \
    \
    wayland \
    wayland-protocols \
    mesa \
"
#    zsh-syntax-highlighting 
#     zsh-autosuggestions
