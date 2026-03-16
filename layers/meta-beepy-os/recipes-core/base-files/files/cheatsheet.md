=============================================
        Sway Cheatsheet -- Beepy OS
=============================================

  Mod = Super (Win/Berry key)

---------------------------------------------
  KEYBOARD LAYERS
---------------------------------------------
  Key   Base  Sym   3rd   Win
  ---   ----  ---   ---   ---
  Q      q     #     {
  W      w     1     }     F1
  E      e     2     [     F2
  R      r     3     ]     F3
  T      t     (     <     F11
  Y      y     )     >     F12
  U      u     _     ^     PgUp
  I      i     -     ~
  O      o     +     =     PgDn
  P      p     @     |
  A      a     *
  S      s     4     `     F4
  D      d     5     %     F5
  F      f     6     \     F6
  G      g     /
  H      h     :           left
  J      j     ;           down
  K      k     '           up
  L      l     "           right
  Z      z     7     &     F7
  X      x     8     *     F8
  C      c     9           F9
  V      v     ?           F10
  B      b     !
  N      n     ,           Home
  M      m     .           End
  $      $    mute
  MIC    -     0


---------------------------------------------
  APPLICATIONS
---------------------------------------------
  Mod+Return        Open terminal (foot)
  Mod+A             App launcher (dmenu)

---------------------------------------------
  WINDOW MANAGEMENT
---------------------------------------------
  Mod+Q             Kill focused window
  Mod+G             Toggle fullscreen
  Mod+Space         Toggle floating / tiling
  Mod+B             Split horizontally

---------------------------------------------
  WORKSPACES
---------------------------------------------
  Mod+1..4          Switch to workspace 1-4
  Mod+P             Previous workspace
  Mod+I             Next workspace
  Mod+Shift+P       Move window to prev workspace
  Mod+Shift+I       Move window to next workspace

---------------------------------------------
  FOCUS
---------------------------------------------
  Keyboard focus not available (hjkl send
  bare arrow keys -- see MOD4 layer below).
  Use touchpad or mouse to move Sway focus.

---------------------------------------------
  MOD4 LAYER  (hold Win key)
---------------------------------------------
  F-keys (key with matching SYM digit):

  Win+W=F1   Win+E=F2   Win+R=F3
  Win+S=F4   Win+D=F5   Win+F=F6
  Win+Z=F7   Win+X=F8   Win+C=F9
  Win+V=F10  Win+T=F11  Win+Y=F12

  Navigation:
  Win+H = left    Win+J = down
  Win+K = up      Win+L = right
  Win+U = PgUp    Win+O = PgDn
  Win+N = Home    Win+M = End

  Unmapped keys pass through as Win+key.
  Lone Win tap -> META (opens Sway launcher).

---------------------------------------------
  SYM LAYER  (tap or hold SYM)
---------------------------------------------
  Q=#  W=1  E=2  R=3  T=(  Y=)  U=_  I=-
  A=*  S=4  D=5  F=6  H=:  J=;  K='  L="
       Z=7  X=8  C=9  G=/  B=!  V=?
  MIC=0  N=,  M=.  $=mute  O=+  P=@

---------------------------------------------
  SYM + SHIFT  (third layer)
---------------------------------------------
  Q={  W=}  E=[  R=]  T=<  Y=>  U=^  I=~
  O==  P=|
  S=`  D=%  F=\  Z=&  X=*  C=9

---------------------------------------------
  MODIFIERS  (sticky)
---------------------------------------------
  Shift           [S]  Uppercase
  Alt (bot-left)  [A]  Alt modifier
  SYM             [S]  Symbol layer
  CALL ON         [C]  Ctrl (sticky)

  tap        = one-shot (next key only)
  hold       = continuous
  double-tap = locked (until tapped again)

---------------------------------------------
  TOUCHPAD
---------------------------------------------
  Click             Activate (sends arrows)
  Click again       Send Enter (while active)
  MENU              Deactivate (while active)
  Hold Shift        Temporarily activate
  Alt (tap)         Toggle mouse mode

  Mouse mode: touchpad sends REL_X/REL_Y.
  Active: T indicator shown in top bar.

  Persistent settings:
    echo mouse  | sudo tee \
      /sys/module/beepy_kbd/parameters/touch_as
    echo always | sudo tee \
      /sys/module/beepy_kbd/parameters/touch_act

---------------------------------------------
  FOOT TERMINAL
---------------------------------------------
  Ctrl+K    Scroll up one line
  Ctrl+J    Scroll down one line
  Ctrl+U    Scroll up one page
  Ctrl+D    Scroll down one page

---------------------------------------------
  MOUSE
---------------------------------------------
  Ctrl+LMB  Emulate right click

