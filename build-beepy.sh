#!/usr/bin/env bash
#set -eo pipefail

ROOT_DIR="$(cd "$(dirname "$0")" && pwd)"

# ------------------
# Configuration
# ------------------
#BUILD_DIR="build-beepy"

#BUILD_DIR="$ROOT_DIR/builds/build-beepy-minimal"
BUILD_DIR="$ROOT_DIR/builds/build-beepy-gui"

#IMAGE="beepy-image-minimal"
IMAGE="beepy-image-gui"

#MACHINE="raspberrypi0-2w"
MACHINE="colorberry-rpi"

DISTRO="beepy"



ROOT_DIR="$(cd "$(dirname "$0")" && pwd)"
POKY_DIR="$ROOT_DIR/poky"

CACHE_DIR="$ROOT_DIR/yocto-cache"
DL_DIR="$CACHE_DIR/downloads"
SSTATE_DIR="$CACHE_DIR/sstate"

mkdir -p "$DL_DIR"
mkdir -p "$SSTATE_DIR"
mkdir -p "$BUILD_DIR"

export DL_DIR
export SSTATE_DIR
export BB_SANDBOX="none"
export UNINATIVE_ENABLED="0"

export BB_ENV_PASSTHROUGH_ADDITIONS="\
${BB_ENV_PASSTHROUGH_ADDITIONS:-} \
UNINATIVE_ENABLED \
BB_SANDBOX \
DL_DIR \
SSTATE_DIR \
"

# ------------------
# Helpers
# ------------------
msg() {
    echo
    echo "==== $* ===="
    echo
}

need_cmd() {
    command -v "$1" >/dev/null 2>&1 || {
        echo "ERROR: required command '$1' not found"
        exit 1
    }
}

# ------------------
# Sanity checks
# ------------------
for c in git python3 gcc make tar xz; do
    need_cmd "$c"
done

[ -d "$POKY_DIR" ] || {
    echo "ERROR: poky directory not found at: $POKY_DIR"
    exit 1
}

# ------------------
# Init build environment
# ------------------
msg "Initializing Yocto build environment"

cd "$POKY_DIR"

# Allow required host tools (linux-libc-headers)
export HOSTTOOLS="${HOSTTOOLS:-} bison flex"

# shellcheck disable=SC1091

echo source ./oe-init-build-env "$BUILD_DIR"
source ./oe-init-build-env "$BUILD_DIR"


# ------------------
# Add layers (idempotent)
# ------------------
msg "Adding layers"

add_layer() {
    local name="$1"
    local path="$2"

    if ! bitbake-layers show-layers | awk '{print $1}' | grep -qx "$name"; then
        bitbake-layers add-layer "$path"
    fi
}

add_layer meta-raspberrypi   $ROOT_DIR/layers/meta-raspberrypi
add_layer meta-oe            $ROOT_DIR/layers/meta-openembedded/meta-oe
add_layer meta-python        $ROOT_DIR/layers/meta-openembedded/meta-python
add_layer meta-multimedia    $ROOT_DIR/layers/meta-openembedded/meta-multimedia
add_layer meta-networking    $ROOT_DIR/layers/meta-openembedded/meta-networking
add_layer meta-wayland       $ROOT_DIR/layers/meta-wayland
add_layer meta-webkit        $ROOT_DIR/layers/meta-webkit
add_layer meta-security      $ROOT_DIR/layers/meta-security
add_layer beepy              $ROOT_DIR/layers/meta-beepy-os
add_layer meta-beepy-security $ROOT_DIR/layers/meta-beepy-security


# ------------------
# local.conf (minimal)
# ------------------
msg "Configuring local.conf"

CONF_FILE="conf/local.conf"

# append_if_missing() {
#     local key="$1"
#     local value="$2"

#     grep -q "^${key}" "$CONF_FILE" || echo "$value" >>"$CONF_FILE"
# }
# append_if_missing MACHINE "MACHINE = \"$MACHINE\""
# append_if_missing DISTRO  "DISTRO  = \"$DISTRO\""

set_conf_var() {
    local key="$1"
    local value="$2"

    if grep -qE "^[[:space:]]*${key}[[:space:]]*=" "$CONF_FILE"; then
        sed -i -E "s|^[[:space:]]*${key}[[:space:]]*=.*|${key} = \"${value}\"|" "$CONF_FILE"
    else
        echo "${key} = \"${value}\"" >>"$CONF_FILE"
    fi
}

set_conf_var MACHINE "$MACHINE"
set_conf_var DISTRO  "$DISTRO"
set_conf_var BB_GENERATE_MIRROR_TARBALLS "1"
set_conf_var BB_FETCH_PREMIRRORONLY "0"
set_conf_var CONNECTIVITY_CHECK_URIS ""
#set_conf_var BB_NO_NETWORK "1"

grep ^MACHINE $CONF_FILE



# Parallel build (safe)
grep -q '^BB_NUMBER_THREADS' "$CONF_FILE" || cat >>"$CONF_FILE" <<EOF

# ---- BeePy build tuning ----
BB_NUMBER_THREADS ?= "$(nproc)"
PARALLEL_MAKE ?= "-j$(nproc)"
INHERIT += "rm_work"

EOF

msg "Show layers:"
bitbake-layers show-layers

#bitbake -e | grep ^MACHINE=
#bitbake -e | grep ^DEFAULTTUNE=
#bitbake -e | grep ^TUNE_ARCH=

#bitbake -e | grep -E '^(DEFAULTTUNE|TUNE_ARCH|TUNE_PKGARCH)='
#bitbake -e | grep -E '^(MACHINE|DEFAULTTUNE|TUNE_ARCH|MACHINEOVERRIDES)='



#bitbake -c cleanall virtual/kernel

#bitbake -c clean base-files
#bitbake -c fetch base-files

#bitbake bettercap -c cleanall


#bash
#echo  "Exit debug"
#bitbake -c fetchall world
#bitbake -c fetchall beepy-image-gui
#bitbake "$IMAGE" --runall=fetch
#exit 0



# ------------------
# Build image
# ------------------
msg "Building image: $IMAGE"
#bitbake -c cleansstate virtual/kernel
#bitbake -c cleansstate "$IMAGE"
#bitbake -e "$IMAGE" | grep RPI_EXTRA_CMDLINE

#bitbake -e virtual/kernel | grep -E "ARM64|KERNEL_IMAGETYPE"
#bitbake -e "$IMAGE" | grep "^ARM64="


#bitbake "$IMAGE" -c rootfs -f
#bitbake linux-raspberrypi -c clean

#bitbake -c cleansstate beepy-kbd  jdi-drm-rpi  jdi-drm-rpi-key

#bitbake jdi-drm-rpi jdi-drm-rpi-key beepy-kbd  -c cleanall

#bitbake -e beepy-image-gui | grep ^DISTRO_FEATURES=

#bitbake -c cleanall wayland-protocols wlroots sway foot
#bitbake -c clean packagegroup-beepy-gui  beepy-kbd  jdi-drm-rpi  jdi-drm-rpi-key

#bitbake-layers show-recipes | grep bemenu

#bitbake packagegroup-beepy-gui foot networkmanager -c 
#bitbake -c clean packagegroup-beepy

#bitbake jdi-drm-rpi -c cleanall
#bitbake kismet -c cleanall
#bitbake beepy-monitor-mode -c cleanall
#bitbake bettercap -c cleanall

#bitbake nexutil -c cleansstate 
#bitbake -c cleansstate linux-raspberrypi
#bitbake linux-raspberrypi

#bitbake -c cleansstate linux-raspberrypi && bitbake linux-raspberrypi && bitbake beepy-image-gui
#bitbake virtual/kernel -c cleansstate && bitbake beepy-image-minimal
#bitbake beepy-image-minimal

#bitbake "$IMAGE" -c cleansstate
bitbake "$IMAGE"
#bitbake beepy-image-gui --runall=fetch
#bitbake "$IMAGE" --runall=fetch


#bitbake -c compile -f bettercap




#oe-pkgdata-util list-pkgs | grep kernel-module-usbnet

#bitbake "$IMAGE" -c rootfs -C compile


#####################################################
#bitbake -e wpa-supplicant | grep PACKAGECONFIG=


#bitbake -c clean dosbox-staging
#bitbake dosbox-staging


#bitbake -c cleanall data-grow
#bitbake data-grow

#bitbake -c cleanall dosbox-staging
#bitbake dosbox-staging

#bitbake -c cleanall dosbox
#bitbake dosbox

#bitbake dosbox-x

#bitbake -c cleanall libsdl2 dosbox-x 
#bitbake libsdl2
#bitbake dosbox-x



#bitbake dosbox-x -c cleanall
#bitbake dosbox-x

#bitbake dosmenu -c cleanall
#bitbake dosmenu


#bitbake jdi-drm-rpi -c cleanall
#bitbake jdi-drm-rpi

#bitbake jdi-drm-rpi-key -c cleanall
#bitbake jdi-drm-rpi-key

#bitbake beepy-kbd -c cleanall
#bitbake beepy-kbd

#bitbake jdi-drm-rpi jdi-drm-rpi-key beepy-kbd  -c cleanall
#bitbake jdi-drm-rpi jdi-drm-rpi-key beepy-kbd 

#bitbake sway -c cleanall
#bitbake sway

#bitbake packagegroup-beepy-gui -c cleanall
#bitbake beepy-image-gui
#bitbake -e packagegroup-beepy-gui | grep ^PACKAGE_ARCH=
#bitbake -e beepy-image-gui | grep IMAGE_INSTALL=
#bitbake-layers show-recipes | grep -i bemenu


#####################################################

# bitbake -c cleansstate wpa-supplicant
# bitbake -c cleansstate beepy-wifi-provision
# bitbake beepy-image-minimal



#bitbake -c clean beepy-kbd
#bitbake beepy-kbd


# bitbake -c clean jdi-drm-rpi-key
# bitbake jdi-drm-rpi-key

#bitbake -c clean base-files
#bitbake base-files

#bitbake -c clean linux-raspberrypi
#bitbake linux-raspberrypi

#bitbake -c cleanall jdi-drm-rpi-key  jdi-drm-rpi


#bitbake -c clean jdi-drm-rpi 
#bitbake jdi-drm-rpi

#bitbake -c clean jdi-drm-rpi-key
#bitbake jdi-drm-rpi-key

#bitbake linux-libc-headers -c do_install -f -v -D
#bitbake linux-libc-headers -c do_install -f -v
#bitbake linux-libc-headers -c do_install -f -v -D
#BB_TASK_LOGGER=console bitbake linux-libc-headers -c do_install -f -v -DD
#bitbake linux-libc-headers -c do_install -f -v
#bitbake linux-libc-headers -c do_install -f -v --traceback
#bitbake -e linux-libc-headers | grep -E '^do_install\[network\]|^BB_NO_NETWORK='



# ------------------
# Result
# ------------------
#msg "Build completed successfully"

#IMAGE_DIR="$PWD/tmp/deploy/images/$MACHINE"
#echo "Images available in:"
#echo "  $IMAGE_DIR"
#ls -1 "$IMAGE_DIR" || true
