# Sway Cheatsheet — Beepy OS

> `Mod` = Super (Win/Berry key)

---

## Applications

| Shortcut | Action |
|---|---|
| `Mod + Return` | Open terminal (foot) |
| `Mod + A` | App launcher (dmenu) |

---

## Window Management

| Shortcut | Action |
|---|---|
| `Mod + Q` | Kill focused window |
| `Mod + G` | Toggle fullscreen |
| `Mod + Space` | Toggle floating / tiling |
| `Mod + B` | Split horizontally |

---

## Focus

Focus movement via keyboard is not available on the built-in keyboard —
`Mod+H/J/K/L` emit bare arrow keys (for terminal/vim use), not Sway focus
commands. Use the touchpad or an external pointer device to move focus.

| Shortcut | Action |
|---|---|
| `Mod + ←/↓/↑/→` | Focus left/down/up/right (external keyboard only) |

---

## Workspaces

| Shortcut | Action |
|---|---|
| `Mod + 1..4` | Switch to workspace 1–4 |
| `Mod + P` | Previous workspace |
| `Mod + I` | Next workspace |
| `Mod + Shift + P` | Move window to previous workspace |
| `Mod + Shift + I` | Move window to next workspace |

---

## Mouse

| Shortcut | Action |
|---|---|
| `Ctrl + LMB` | Emulate right click |

---

## Beepy Keyboard Driver

### MOD4 Layer (hold Win/Berry key)

Keys remapped at driver level — active in **all** applications (terminal, vim, etc.).

| Mod + key | Output | | Mod + key | Output |
|---|---|---|---|---|
| `W` | F1 | | `S` | F4 |
| `E` | F2 | | `D` | F5 |
| `R` | F3 | | `F` | F6 |
| `Z` | F7 | | `T` | F11 |
| `X` | F8 | | `Y` | F12 |
| `C` | F9 | | | |
| `V` | F10 | | | |

| Mod + key | Output |
|---|---|
| `H` | ← |
| `J` | ↓ |
| `K` | ↑ |
| `L` | → |
| `U` | Page Up |
| `O` | Page Down |
| `N` | Home |
| `M` | End |

> Unmapped keys pass through as `Mod4+key` so Sway bindings like `Mod+Q`, `Mod+A`,
> `Mod+1..4`, `Mod+B`, `Mod+G`, `Mod+I`, `Mod+P`, `Mod+Return` still work.
>
> Lone Win tap (no mapped key) → META key (opens Sway launcher if configured).

---

### Modifier Keys (sticky)

| Key | Indicator | Behavior |
|---|---|---|
| `Shift` | `⇧` | Uppercase / sticky |
| `Alt` (bottom-left) | `A` | Alt modifier (sticky) |
| `SYM` | `S` | Second symbol layer |
| `CALL ON` (top-left) | `C` | Ctrl (sticky) |

> Sticky: tap = one-shot (next key only), hold = continuous, double-tap = locked.

---

### SYM Layer (tap or hold SYM)

| Key | Symbol | | Key | Symbol |
|---|---|---|---|---|
| `Q` | `#` | | `A` | `*` |
| `W` | `1` | | `S` | `4` |
| `E` | `2` | | `D` | `5` |
| `R` | `3` | | `F` | `6` |
| `T` | `(` | | `Z` | `7` |
| `Y` | `)` | | `X` | `8` |
| `U` | `_` | | `C` | `9` |
| `I` | `-` | | `V` | `?` |
| `O` | `+` | | `B` | `!` |
| `P` | `@` | | `N` | `,` |
| `H` | `:` | | `M` | `.` |
| `J` | `;` | | `$` | mute |
| `K` | `'` | | `MIC` | `0` |
| `L` | `"` | | | |

---

### SYM + Shift Layer (third layer)

| Key | Symbol | | Key | Symbol |
|---|---|---|---|---|
| `Q` | `{` | | `S` | `` ` `` |
| `W` | `}` | | `D` | `%` |
| `E` | `[` | | `F` | `\` |
| `R` | `]` | | `Z` | `&` |
| `T` | `<` | | `X` | `*` |
| `Y` | `>` | | `C` | `9` |
| `U` | `^` | | | |
| `I` | `~` | | | |
| `O` | `=` | | | |
| `P` | `\|` | | | |

---

### Touchpad Modes

| Action | Result |
|---|---|
| Click touchpad | Activate touchpad → sends arrow keys |
| Click touchpad again (active) | Send `Enter` |
| `MENU` while touchpad active | Disable touchpad |
| Hold `Shift` | Temporarily activate touchpad |
| `Alt` tap | Toggle mouse mode (arrow keys ↔ relative mouse) |

> In mouse mode the touchpad sends `REL_X/REL_Y` instead of arrow keys.
> Active mode shown by `T` indicator (top-right area of screen).

### Touchpad Module Parameters

```sh
# Send mouse events instead of arrow keys (persistent)
echo mouse | sudo tee /sys/module/beepy_kbd/parameters/touch_as

# Always-on touchpad (no click to enable)
echo always | sudo tee /sys/module/beepy_kbd/parameters/touch_act
```

---

## foot Terminal

| Shortcut | Action |
|---|---|
| `Ctrl + K` | Scroll up one line |
| `Ctrl + J` | Scroll down one line |
| `Ctrl + U` | Scroll up one page |
| `Ctrl + D` | Scroll down one page |
