#!/usr/bin/env bash
set -e

IMAGE_NAME="beepy-yocto"
IMAGE_TAG="ubuntu-24.04"

SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"

echo "==== Building Yocto Docker image ===="
docker build \
  -f "$SCRIPT_DIR/Dockerfile.yocto" \
  -t "${IMAGE_NAME}:${IMAGE_TAG}" \
  "$SCRIPT_DIR"

echo
echo "Image built:"
echo "  ${IMAGE_NAME}:${IMAGE_TAG}"
