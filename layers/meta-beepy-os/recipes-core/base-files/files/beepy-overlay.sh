#!/bin/sh

mount_overlay() {
    mkdir -p /overlay/$1 /overlay/$1-work /$1
    mount -t overlay overlay -o lowerdir=/$1,upperdir=/overlay/$1,workdir=/overlay/$1-work /$1
}

mount_overlay etc
mount_overlay var
mount_overlay home
