#!/bin/sh
# Sharp backlight toggle by GPIO button (evtest-based)

KEY_CODE=148        # KEY_PROG1
LONG_PRESS=2        # seconds

EVENT_DEV="/dev/input/by-path/platform-gpio-keys-event"

DISP_BL="/sys/module/sharp_drm/parameters/backlit"
KBD_BL="/sys/firmware/beepy/keyboard_backlight"

KBD_ON=120
KBD_OFF=0

# ------------------------------------------------------------
# sanity checks (systemd.path должен это гарантировать, но всё же)
[ -e "$EVENT_DEV" ] || {
    echo "sharp-buttons: input device not found: $EVENT_DEV" >&2
    exit 1
}

[ -w "$DISP_BL" ] || {
    echo "sharp-buttons: display backlight control not found" >&2
    exit 1
}

echo "sharp-buttons: listening on $EVENT_DEV"

# ------------------------------------------------------------
# текущее состояние подсветки
disp_state="$(cat "$DISP_BL" 2>/dev/null || echo 0)"

press_time=0

# ------------------------------------------------------------
# читаем evtest
evtest --grab "$EVENT_DEV" | while read -r line; do
    case "$line" in
        *"type 1 (EV_KEY), code $KEY_CODE"*"value 1"*)
            # button press
            press_time="$(date +%s)"
            ;;
        *"type 1 (EV_KEY), code $KEY_CODE"*"value 0"*)
            # button release
            [ "$press_time" -eq 0 ] && continue

            now="$(date +%s)"
            dt=$((now - press_time))
            press_time=0

            if [ "$dt" -ge "$LONG_PRESS" ]; then
                # LONG PRESS (заглушка)
                echo "sharp-buttons: long press (${dt}s)"
                # TODO: systemctl suspend / poweroff / menu
            else
                # SHORT PRESS → toggle
                if [ "$disp_state" -eq 0 ]; then
                    echo 1 > "$DISP_BL"
                    [ -w "$KBD_BL" ] && echo "$KBD_ON" > "$KBD_BL"
                    disp_state=1
                else
                    echo 0 > "$DISP_BL"
                    [ -w "$KBD_BL" ] && echo "$KBD_OFF" > "$KBD_BL"
                    disp_state=0
                fi
            fi
            ;;
    esac
done
