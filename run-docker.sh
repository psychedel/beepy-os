#!/usr/bin/env bash
set -euo pipefail

IMAGE_NAME="beepy-yocto"
IMAGE_TAG="ubuntu-24.04"

ROOT_DIR="$(cd "$(dirname "$0")" && pwd)"

HOST_UID=$(id -u)
HOST_GID=$(id -g)

# Host directories
POKY_HOST="$ROOT_DIR/poky"
BUILD_HOST="$POKY_HOST/build-beepy"
CACHE_HOST="$ROOT_DIR/yocto-cache"

mkdir -p \
    "$BUILD_HOST" \
    "$CACHE_HOST/downloads" \
    "$CACHE_HOST/sstate" \
    "$ROOT_DIR/builds"

#docker run --rm -it \
#  --hostname beepy-yocto \
#  --user "${HOST_UID}:${HOST_GID}" \
#  -v "$POKY_HOST:/work/poky:Z,ro" \
#  -v "$BUILD_HOST:/work/poky/build-beepy:Z" \
#  -v "$CACHE_HOST:/work/yocto-cache:Z" \
#  -v "$ROOT_DIR/yocto-build.sh:/work/yocto-build.sh:Z,ro" \
#  -v "$ROOT_DIR/build-beepy.sh:/work/build-beepy.sh:Z,ro" \
#  -w /work \
#  "${IMAGE_NAME}:${IMAGE_TAG}" \
#  bash 
 

docker run --rm -it \
  --hostname beepy-yocto \
  --user "${HOST_UID}:${HOST_GID}" \
  -v "$ROOT_DIR/src:/work/src:Z" \
  -v "$POKY_HOST:/work/poky:Z,ro" \
  -v "$ROOT_DIR/builds:/work/builds:Z" \
  -v "$ROOT_DIR/layers:/work/layers:Z" \
  -v "$CACHE_HOST:/work/yocto-cache:Z" \
  -v "$ROOT_DIR/yocto-build.sh:/work/yocto-build.sh:Z,ro" \
  -v "$ROOT_DIR/build-beepy.sh:/work/build-beepy.sh:Z,ro" \
  -w /work \
  "${IMAGE_NAME}:${IMAGE_TAG}" \
  bash


  #/work/yocto-build.sh
