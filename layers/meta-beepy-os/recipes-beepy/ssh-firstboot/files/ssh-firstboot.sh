#!/bin/sh
set -e

echo "[firstboot] injecting ssh key"

mkdir -p /root/.ssh
chmod 700 /root/.ssh

if [ -f /etc/ssh/authorized_keys.firstboot ]; then
    cat /etc/ssh/authorized_keys.firstboot >> /root/.ssh/authorized_keys
fi

chmod 600 /root/.ssh/authorized_keys

echo "[firstboot] done"
