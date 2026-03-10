#!/bin/sh
set -e

DISK=/dev/mmcblk0
#PART=4 #for A/B partitions
PART=3
DEV=${DISK}p${PART}

# Grow partition to fill remaining disk space using sfdisk
echo ", +" | sfdisk --no-reread -N $PART $DISK
# Update kernel's view of the partition size (may fail if already correct)
partx -u -n $PART $DISK || true

resize2fs $DEV

touch /data/.grown

# Create standard subdirectories
mkdir -p /data/roms/dos
mkdir -p /data/config

# Set ownership to beepy user
chown -R beepy:beepy /data
