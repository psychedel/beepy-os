#!/bin/sh
# Sharp DRM backlight helper

BACKLIGHT="/sys/class/backlight/sharp-drm-backlight"
DEFAULT_BRIGHTNESS=80
TIMEOUT=10

i=0
while [ ! -d "$BACKLIGHT" ] && [ $i -lt $TIMEOUT ]; do
    sleep 1
    i=$((i + 1))
done

if [ ! -d "$BACKLIGHT" ]; then
    echo "sharp-backlight: backlight device not found" >&2
    exit 1
fi

MAX=$(cat "$BACKLIGHT/max_brightness")
VAL=$((MAX * DEFAULT_BRIGHTNESS / 100))

echo "$VAL" > "$BACKLIGHT/brightness"
