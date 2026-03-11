╔══════════════════════════════════════════════╗
║         Sway Cheatsheet — Beepy OS           ║
╚══════════════════════════════════════════════╝

  Mod = Super (Win key)

══════════════════════════════════════════════
  APPLICATIONS
══════════════════════════════════════════════
  Mod+Return        Open terminal (foot)
  Mod+D             App launcher (dmenu)

══════════════════════════════════════════════
  WINDOW MANAGEMENT
══════════════════════════════════════════════
  Mod+Q             Kill focused window
  Mod+F             Toggle fullscreen
  Mod+Space         Toggle floating / tiling
  Mod+T             Tabbed layout
  Mod+V             Split vertically
  Mod+B             Split horizontally

══════════════════════════════════════════════
  FOCUS
══════════════════════════════════════════════
  Mod+H / ←         Focus left
  Mod+L / →         Focus right
  Mod+K / ↑         Focus up
  Mod+J / ↓         Focus down

══════════════════════════════════════════════
  WORKSPACES
══════════════════════════════════════════════
  Mod+1..4          Switch to workspace 1–4
  Mod+U             Previous workspace
  Mod+I             Next workspace
  Mod+Shift+U       Move window to previous workspace
  Mod+Shift+I       Move window to next workspace

══════════════════════════════════════════════
  RESIZE MODE   [ Mod+R ] → [ Enter / Esc ]
══════════════════════════════════════════════
  H                 Shrink width  10px
  L                 Grow width    10px
  K                 Shrink height 10px
  J                 Grow height   10px

══════════════════════════════════════════════
  BEEPY KEYBOARD — MODIFIERS  (sticky)
══════════════════════════════════════════════
  Shift             ⇧   Uppercase / sticky modifier
  Physical Alt      a   Symbols on keys (Alt+M → .)
  Symbol            S   Extra symbols via AltGr keymap
  Call (top-left)   ^   Control (sticky)

  Sticky: tap = apply to next key, hold = continuous.
  Physical Alt + Enter → Tab

══════════════════════════════════════════════
  BEEPY KEYBOARD — TOUCHPAD
══════════════════════════════════════════════
  Click                 Enable touchpad (arrow keys)
  Click again           Send Enter (while active)
  Back                  Disable touchpad (while active)
  Hold Shift            Temporarily enable touchpad
  Alt (tap)             Toggle mouse mode (arrows ↔ mouse)

  In mouse mode touchpad sends REL_X/REL_Y.
  Active mode shown by ⊙ indicator (top-right corner).

  Persistent settings:
    echo mouse  | sudo tee /sys/module/beepy_kbd/parameters/touch_as
    echo always | sudo tee /sys/module/beepy_kbd/parameters/touch_act

══════════════════════════════════════════════
  MOUSE
══════════════════════════════════════════════
  Ctrl+LMB          Emulate right click (sway)

══════════════════════════════════════════════
  SYSTEM
══════════════════════════════════════════════
  Mod+C             Reload sway config
  Mod+E             Exit sway

