# Changelog

All notable changes to BeePy OS will be documented in this file.

---

## [0.1.0] — 2026-03-11

First public release of BeePy OS — a Yocto-based Linux distribution purpose-built for the Beepy handheld device (Raspberry Pi Zero 2W, Sharp Memory LCD, BlackBerry keyboard).

### Hardware Support

- **Raspberry Pi Zero 2W** (BCM2710A1), Linux kernel 6.6
- **Sharp Memory LCD** — custom out-of-tree DRM kernel module (`jdi-drm-rpi`), auto-loaded on boot
- **BlackBerry/Beepy keyboard** — custom kernel driver (`beepy-kbd`):
  - Full keymap including symbols printed on key faces
  - Sticky modifiers: Shift, Alt (symbols), Symbol (AltGr), Call (Control)
  - Touchpad with arrow-key mode and relative mouse mode, switchable at runtime via `/sys/module/beepy_kbd/parameters/`
- **GPIO buttons** with DT overlay, backlight control script, and systemd button handler service
- **USB gadget networking** — `usb0` interface with DHCP server at 192.168.7.2 (SSH over USB cable)
- Kernel config fragments: GPIO keys, SPI display, USB networking

### OS Foundation

- Two image variants: `beepy-image-minimal` (console only) and `beepy-image-gui` (Sway/Wayland + security tooling)
- 3-partition WIC layout:
  | # | Label   | Size      | FS    | Mount |
  |---|---------|-----------|-------|-------|
  | 1 | boot    | 256 MB    | vfat  | /boot |
  | 2 | rootfsA | 3072 MB   | ext4  | /     |
  | 3 | data    | remaining | exFAT | /data |
- `/data` partition auto-created and expanded to fill the SD card on first boot; exFAT (natively readable on Windows)
- SSH authorized keys injection and host key generation on first boot
- NetworkManager with WPA2/WPA3 support
- Dropbear SSH server
- sudo pre-configured for `beepy` user; added to `render` and `seat` groups
- `beepy-menu` — TUI main application launcher
- Interactive welcome screen with keyboard cheatsheet shown on first login

### Desktop Environment (GUI image)

- **Sway** (Wayland compositor) — runs as `beepy` user via D-Bus session service; sudo rules for privileged operations
- **Foot** terminal emulator with Beepy-tuned config
- **Waybar** status bar with custom network status script
- **dmenu-wayland** application launcher
- **swaync** notification center, **mako** notification daemon, **swaylock**, **swaybg**
- Right-click emulated via `Ctrl+LMB` Sway binding
- Custom fontconfig
- zsh available as an alternative shell
- Keyboard shortcuts documented in `docs/sway-cheatsheet.md`

### WiFi & Networking

- **Nexmon-patched BCM43430A1 firmware** — 802.11 monitor mode on built-in WiFi chip:
  - `brcmfmac-nexmon-monitor-6.6.patch` — monitor mode support for kernel 6.6
  - `brcmfmac-nexmon-arphrd-monitor-fix.patch` — correct `ARPHRD_IEEE80211_RADIOTAP` interface type
  - `brcmfmac-nexmon-radiotap-rxfix.patch` — correct radiotap headers on received 802.11 frames
  - `brcmfmac-nexmon-mon-tx-carrier.patch` — fix TX carrier/queue for monitor interface
  - `brcmfmac-disable-4way-handshake-offload.patch` — disable WPA handshake offload
  - `monitor-mode.sh` — toggle script for monitor ↔ managed mode
  - `beepy-wifi-restore.service` — auto-restores firmware on boot
- **Kismet** (2023-07-R2) — wireless IDS and packet capture with web UI
- **nexutil** — Nexmon firmware control utility (channel, custom ioctls via NETLINK_USER)
- Network diagnostic tools: `nmap`, `tcpdump`, `mtr`, `traceroute`, `netcat`, `socat`, `iperf3`, `bmon`, `netsniff-ng`, `iw`, `curl`, `wget`, `bind-utils`

### Security Tooling (GUI image)

- **Aircrack-ng** (1.6) — WEP/WPA/WPA2 cracking suite
- **Bettercap** — network MITM and recon framework (WiFi, BLE, Ethernet)
- **Wifite** — automated WiFi auditing tool
- **wireless-tools** (v29) — `iwconfig`/`iwlist` utilities
- **iwlist-shim** — compatibility shim for legacy wireless tools
- **fixradiotap** — radiotap frame normalization utility
- **wordlists** — WPA/WPA2 password lists from SecLists
- **beepy-net-menu** — TUI security menu: monitor mode, packet capture, aircrack, wifite, bettercap, nmap

### Game Emulation (GUI image)

- **DOSBox** (v0.74-3) — classic DOS emulator
- **DOSBox-Staging** (v0.82.3) — modern SDL2 fork with default config
- **DOSBox-X** — extended DOS emulator; uses GLES2 renderer; Wayland null-window crash patched
- **dosmenu** — SDL2 game browser with `.exe` file picker and mouse support

### System Tools

- tmux, vim, htop, rsync, lsof, strace, tree, exfatprogs
