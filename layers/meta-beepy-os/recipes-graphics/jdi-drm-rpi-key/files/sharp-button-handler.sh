#!/bin/sh
# Handle gpio-keys backlight button

EVENT_DEV="/dev/input/by-path/platform-gpio-keys-event"
BACKLIGHT="/sys/class/backlight/sharp-drm-backlight"

# wait for input device
for i in $(seq 1 10); do
    [ -e "$EVENT_DEV" ] && break
    sleep 1
done

[ -e "$EVENT_DEV" ] || exit 1
[ -d "$BACKLIGHT" ] || exit 1

MAX=$(cat "$BACKLIGHT/max_brightness")

evtest "$EVENT_DEV" | while read -r line; do
    echo "$line" | grep -q "KEY_BRIGHTNESS_TOGGLE.*value 1" || continue

    CUR=$(cat "$BACKLIGHT/brightness")

    if [ "$CUR" -gt 0 ]; then
        echo 0 > "$BACKLIGHT/brightness"
    else
        echo $((MAX / 2)) > "$BACKLIGHT/brightness"
    fi
done
