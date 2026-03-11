# Sway Cheatsheet — Beepy OS

> `Mod` = Super (Win key)

---

## Applications

| Shortcut | Action |
|---|---|
| `Mod + Return` | Open terminal (foot) |
| `Mod + D` | App launcher (dmenu) |

---

## Window Management

| Shortcut | Action |
|---|---|
| `Mod + Q` | Kill focused window |
| `Mod + F` | Toggle fullscreen |
| `Mod + Space` | Toggle floating / tiling |
| `Mod + T` | Tabbed layout |
| `Mod + V` | Split vertically |
| `Mod + B` | Split horizontally |

---

## Focus

| Shortcut | Action |
|---|---|
| `Mod + H` / `Mod + ←` | Focus left |
| `Mod + L` / `Mod + →` | Focus right |
| `Mod + K` / `Mod + ↑` | Focus up |
| `Mod + J` / `Mod + ↓` | Focus down |

---

## Workspaces

| Shortcut | Action |
|---|---|
| `Mod + 1..4` | Switch to workspace 1–4 |
| `Mod + U` | Previous workspace |
| `Mod + I` | Next workspace |
| `Mod + Shift + U` | Move window to previous workspace |
| `Mod + Shift + I` | Move window to next workspace |

---

## Resize Mode

Enter: `Mod + R` — Exit: `Enter` or `Escape`

| Key | Action |
|---|---|
| `H` | Shrink width 10px |
| `L` | Grow width 10px |
| `K` | Shrink height 10px |
| `J` | Grow height 10px |

---

## Beepy Keyboard Driver

### Modifier Keys (sticky)

| Key | Indicator | Action |
|---|---|---|
| `Shift` | `⇧` | Uppercase / sticky modifier |
| `Physical Alt` (bottom-left) | `a` | Symbols printed on keys (e.g. `Alt+M` → `.`) |
| `Symbol` | `S` | Extra symbols via AltGr keymap |
| `Call` (top-left) | `^` | Control (sticky) |

> Sticky = tap to apply to next keypress, hold to apply continuously.
> `Physical Alt + Enter` → `Tab`

### Touchpad Modes

| Action | Result |
|---|---|
| Click touchpad | Enable touchpad → sends arrow keys |
| Click touchpad again (while active) | Send `Enter` |
| `Back` while touchpad active | Disable touchpad |
| Hold `Shift` | Temporarily enable touchpad |
| `Alt` key (tap) | Toggle mouse mode (arrow keys ↔ relative mouse) |

> In mouse mode the touchpad sends `REL_X/REL_Y` instead of arrow keys.
> Active mode shown by `⊙` indicator (top-right corner).

### Touchpad Module Parameters

```sh
# Send mouse events instead of arrow keys (persistent)
echo mouse | sudo tee /sys/module/beepy_kbd/parameters/touch_as

# Always-on touchpad (no click to enable)
echo always | sudo tee /sys/module/beepy_kbd/parameters/touch_act
```

---

## Mouse

| Shortcut | Action |
|---|---|
| `Ctrl + LMB` | Emulate right click (sway) |

---

## System

| Shortcut | Action |
|---|---|
| `Mod + C` | Reload sway config |
| `Mod + E` | Exit sway |
