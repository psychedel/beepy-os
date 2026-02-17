#!/bin/sh

STATE="$(nmcli -t -f WIFI g)"
SSID="$(nmcli -t -f ACTIVE,SSID dev wifi | grep '^yes' | cut -d: -f2)"

if [ "$STATE" != "enabled" ]; then
    echo "W OFF"
elif [ -n "$SSID" ]; then
    echo "W $SSID"
else
    echo "W ?"
fi
