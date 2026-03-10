# Building the Nexmon Firmware for BCM43430A1

Chip: BCM43430A1 (Raspberry Pi Zero 2W)
Firmware version: 7.45.41.46 (downgraded from 7.45.96.x — required for nexmon)

## Getting the Source

Nexmon is included as a git submodule at `src/nexmon/`. If it is not yet initialized:

```bash
cd ~/home/beepy-os
git submodule update --init src/nexmon
```

To clone it manually (outside the project):

```bash
git clone https://github.com/seemoo-lab/nexmon.git
```

## Dependencies (Fedora)

```bash
sudo dnf install -y \
    glibc.i686 libgcc.i686 libstdc++.i686 zlib-ng-compat.i686 \
    qpdf \
    git make
```

> `qpdf` provides `zlib-flate`, needed to compress ucode during the build.
> `*.i686` packages are required for the bundled 32-bit ARM cross-compiler inside nexmon.

## Source Layout

```
src/nexmon/                                    # nexmon submodule (seemoo-lab/nexmon)
└── patches/bcm43430a1/7_45_41_46/nexmon/     # patch for our chip/firmware version
    ├── src/injection.c                        # wl_send_hook + inject_frame()
    ├── src/monitormode.c                      # monitor mode activation via ioctl
    ├── src/sendframe.c                        # over-the-air frame transmission
    └── brcmfmac43430-sdio.bin                 # OUTPUT file produced by make
```

## Build Steps

```bash
cd src/nexmon

# Set up build environment (CC, NEXMON_ROOT, ZLIBFLATE, etc.)
source setup_env.sh

# Step 1: extract ucode and templateram from the stock firmware
cd firmwares/bcm43430a1/7_45_41_46
make

# Step 2: build the nexmon patch
cd ~/home/beepy-os/src/nexmon/patches/bcm43430a1/7_45_41_46/nexmon
make
```

A successful build ends with:
```
APPLYING FLASHPATCHES ...
APPLYING PATCHES      ...
```

The warning `Driver for kernel X.XX not found` is harmless — it only affects host-side utilities.

### Verify the firmware is nexmon-patched (not stock)

```bash
strings brcmfmac43430-sdio.bin | grep nexmon
# Expected output: nexmon_ver: 2.2.2-...
```

## Where to Place the Firmware in the Project

After a successful build, copy the binary into the Yocto recipe:

```bash
cp src/nexmon/patches/bcm43430a1/7_45_41_46/nexmon/brcmfmac43430-sdio.bin \
   layers/meta-beepy-os/recipes-connectivity/beepy-monitor-mode/files/brcmfmac43430-sdio.bin
```

Recipe file layout for `beepy-monitor-mode`:

```
layers/meta-beepy-os/recipes-connectivity/beepy-monitor-mode/
├── beepy-monitor-mode.bb          # BitBake recipe
└── files/
    ├── brcmfmac43430-sdio.bin     # <- nexmon-patched firmware goes here
    ├── brcmfmac43430-sdio.txt     # NVRAM (chip parameters)
    ├── brcmfmac43430-sdio.clm_blob
    ├── monitor-mode.sh            # monitor mode toggle script
    └── LICENSE.txt
```

The firmware is installed on the device at `/usr/share/nexmon/brcmfmac43430-sdio.bin`.
`monitor-mode.sh` loads it at runtime: `rmmod brcmfmac && cp /usr/share/nexmon/... /lib/firmware/... && modprobe brcmfmac`.

## Rebuilding the Image After Updating the Firmware

```bash
cd ~/home/beepy-os
source layers/poky/oe-init-build-env build

bitbake beepy-monitor-mode -c cleansstate
bitbake beepy-image-minimal
```

## Why the Nexmon Firmware Is Required

The stock firmware (MD5: `5f520a38ab4e943bfa1ba102f80fb2a0`) does not contain `wl_send_hook` —
the frame injection hook. Without it, TX injection is impossible: frames are looped back in
software but never transmitted over the air.

The nexmon-patched firmware (MD5: `776a5fd0822c8bd74bf58b652efa78ad`) contains:
- `wl_send_hook`: if `((short*)p->data)[0] == 0` (radiotap header present) → calls `inject_frame()`
- `inject_frame()`: parses the radiotap header, strips it, calls `sendframe()` → real OTA TX injection
