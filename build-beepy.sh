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
    local path="$1"

    # Check by path in bblayers.conf — reliable regardless of internal layer name
    if ! grep -qF "$path" conf/bblayers.conf 2>/dev/null; then
        bitbake-layers add-layer "$path"
    fi
}

add_layer $ROOT_DIR/layers/meta-raspberrypi
add_layer $ROOT_DIR/layers/meta-openembedded/meta-oe
add_layer $ROOT_DIR/layers/meta-openembedded/meta-python
add_layer $ROOT_DIR/layers/meta-openembedded/meta-multimedia
add_layer $ROOT_DIR/layers/meta-openembedded/meta-networking
add_layer $ROOT_DIR/layers/meta-openembedded/meta-filesystems
add_layer $ROOT_DIR/layers/meta-wayland
add_layer $ROOT_DIR/layers/meta-webkit
add_layer $ROOT_DIR/layers/meta-security
add_layer $ROOT_DIR/layers/meta-beepy-os
add_layer $ROOT_DIR/layers/meta-beepy-security


# ------------------
# local.conf (minimal)
# ------------------
msg "Configuring local.conf"

CONF_FILE="conf/local.conf"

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
set_conf_var BB_DANGLINGAPPENDS_ABORTPOLICY "warn"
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

# ------------------
# Build image
# ------------------
msg "Building image: $IMAGE"

bitbake "$IMAGE" -c cleansstate
bitbake "$IMAGE"
