# beepy-os

![Beepy OS](docs/img/1.jpeg)

Yocto-based Linux OS for the [Colorberry / Beepy](https://github.com/hyphenlee/colorberry) device — a Raspberry Pi Zero 2W with a BlackBerry keyboard and e-ink display. Provides a minimal console image and a GUI image (Sway/Wayland) with networking and security tools.

## Build

### 1. Build the Docker image

```bash
./build-docker-image.sh
```

This builds a `beepy-yocto:ubuntu-24.04` image with all Yocto build dependencies.

### 2. Start the build container

```bash
./run-docker.sh
```

Mounts the repo, layers, and `yocto-cache/` into the container and drops you into a shell at `/work`.

### 3. Build the firmware

Inside the container, run the main build script:

```bash
./build-beepy.sh
```

This initializes the Yocto environment, adds all required layers, configures `local.conf`, and builds `beepy-image-gui` (Sway/Wayland with security tooling) by default.

Output images are placed in:

```
builds/build-beepy-gui/tmp/deploy/images/colorberry-rpi/
```

## Flashing

### Full flash (new SD card)

```bash
sudo dd if=beepy-image-gui.wic of=/dev/sdX bs=4M conv=fsync status=progress
```

The `/data` partition is left unformatted in the image and is initialized on first boot by `data-grow.sh` (expanded to fill remaining SD space, formatted as exFAT).

### Update firmware, preserve /data

```bash
sudo ./flash-beepy.sh beepy-image-gui.wic    /dev/sdX
sudo ./flash-beepy.sh beepy-image-gui.wic.gz /dev/sdX
```

Flashes only `/boot` (partition 1) and `/` (partition 2). Partition 3 (`/data`) is **not touched** — files on it survive the update.

### Partition layout

| # | Label    | Size     | FS    | Mount   |
|---|----------|----------|-------|---------|
| 1 | boot     | 256 MB   | vfat  | /boot   |
| 2 | rootfsA  | 3072 MB  | ext4  | /       |
| 3 | data     | remaining| exFAT | /data   |

The `/data` partition is readable on Windows natively (exFAT). On Linux all files are accessible by the `beepy` user and are executable (scripts run without `sudo`).

## Documentation

See [docs/](docs/) for usage guides — updated as the project evolves.

| File | Description |
|------|-------------|
| [sway-cheatsheet.md](docs/sway-cheatsheet.md) | Keyboard shortcuts for the Sway window manager on Beepy OS |
