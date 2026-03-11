#!/bin/sh
set -e

DISK=/dev/mmcblk0
#PART=4 #for A/B partitions
PART=3
DEV=${DISK}p${PART}

# Create partition if it doesn't exist yet (first flash — image no longer includes /data)
if ! partx -s -n $PART $DISK > /dev/null 2>&1; then
    echo "Creating /data partition (partition $PART)"
    echo ",,0c" | sfdisk --no-reread -a $DISK
    # Grow to fill disk and set type before reboot
    echo ", +" | sfdisk --no-reread -N $PART $DISK
    echo "$PART: type=7" | sfdisk --no-reread --part-type $DISK $PART || true
    # Reboot so the kernel reads the fresh partition table cleanly.
    # data-grow-done is NOT touched here, so the service runs again on next boot
    # to format/mount the now-visible partition.
    echo "Partition table updated — rebooting to apply..."
    systemctl reboot
    exit 0
fi

# Grow partition to fill remaining disk space using sfdisk
echo ", +" | sfdisk --no-reread -N $PART $DISK
# Set partition type to 07 (HPFS/NTFS/exFAT) for Windows compatibility
echo "$PART: type=7" | sfdisk --no-reread --part-type $DISK $PART || true
# Update kernel's view of the partition size (may fail if already correct)
partx -u -n $PART $DISK || true
# Wait for udev to settle so blkid sees up-to-date partition content
udevadm settle || true

# Wait for the device node to appear (partx/udev may be async)
for i in $(seq 1 10); do
    [ -b "$DEV" ] && break
    sleep 1
done
if [ ! -b "$DEV" ]; then
    echo "ERROR: $DEV did not appear after 10s" >&2
    exit 1
fi

# Format only if no existing exFAT filesystem (preserves data from previous firmware)
if blkid "$DEV" | grep -q 'TYPE="exfat"'; then
    mount /data
else
    mkfs.exfat -L data $DEV
    mount /data
fi

mkdir -p /data/roms/dos
mkdir -p /data/config

touch /var/lib/data-grow-done
