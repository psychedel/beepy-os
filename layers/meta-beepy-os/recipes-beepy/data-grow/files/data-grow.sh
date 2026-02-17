#!/bin/sh
set -e

DISK=/dev/mmcblk0
#PART=4 #for A/B partitions
PART=3
DEV=${DISK}p${PART}

# Grow partition to fill remaining disk space using sfdisk
echo ", +" | sfdisk --no-reread -N $PART $DISK
blockdev --rereadpt $DISK

resize2fs $DEV

touch /data/.grown
