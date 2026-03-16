=============================================
          Beepy OS -- Quick Reference
=============================================

---------------------------------------------
  PHYSICAL LAYOUT
---------------------------------------------

BASE

  [ CALL ON ] [   WIN   ] [  MENU   ] [ CALL OFF ]

  [ Q ][ W ][ E ][ R ][ T ][ Y ][ U ][ I ][ O ][ P ]
  [ A ][ S ][ D ][ F ][ G ][ H ][ J ][ K ][ L ][ <-- ]
  [ALT][ Z ][ X ][ C ][ V ][ B ][ N ][ M ][ $ ][ ENT ]
  [ ^ ][MIC][        SPACE        ][SYM]         [ ^ ]

SYM  (tap or hold SYM)

  [ CALL ON ] [   WIN   ] [  MENU   ] [ CALL OFF ]

  [ # ][ 1 ][ 2 ][ 3 ][ ( ][ ) ][ _ ][ - ][ + ][ @ ]
  [ * ][ 4 ][ 5 ][ 6 ][ / ][ : ][ ; ][ ' ][ " ][ <-- ]
  [ALT][ 7 ][ 8 ][ 9 ][ ? ][ ! ][ , ][ . ][MUT][ ENT ]
  [ ^ ][ 0 ][        SPACE        ][SYM]         [ ^ ]

SYM + SHIFT  (third layer)

  [ CALL ON ] [   WIN   ] [  MENU   ] [ CALL OFF ]

  [ { ][ } ][ [ ][ ] ][ < ][ > ][ ^ ][ ~ ][ = ][ | ]
  [ * ][ ` ][ % ][ \ ][ / ][ : ][ ; ][ ' ][ " ][ <-- ]
  [ALT][ & ][ * ][ 9 ][ ? ][ ! ][ , ][ . ][MUT][ ENT ]
  [ ^ ][ 0 ][        SPACE        ][SYM]         [ ^ ]

MOD4  (hold WIN)

  [ CALL ON ] [   WIN   ] [  MENU   ] [ CALL OFF ]

  [   ][ F1 ][ F2 ][ F3 ][F11][F12][PgU][   ][PgD][   ]
  [   ][ F4 ][ F5 ][ F6 ][   ][ < ][ v ][ ^ ][ > ][ <-- ]
  [ALT][ F7 ][ F8 ][ F9 ][F10][   ][Hom][End][   ][ ENT ]
  [ ^ ][   ][        SPACE        ][SYM]         [ ^ ]

  * arrows conflict with SYM (SYM runs first)

---------------------------------------------
  KEYBOARD LAYERS  (Sym / 3rd / Win)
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
  SPECIAL KEYS
---------------------------------------------
  WIN (Berry)  Mod4 -- hold=MOD4 layer, tap=META
  MENU         KEY_MENU (back / context menu)
  CALL ON      KEY_PHONE (answer call)
  CALL OFF     KEY_HANGUP (end call)
  MIC          KEY_MICMUTE (mute microphone)
  $            dedicated key, produces "$"
  MUT (SYM+$)  KEY_MUTE (audio mute)

---------------------------------------------
  SCREEN INDICATORS
---------------------------------------------
  ^ (slot 0)   Shift
  C (slot 2)   Ctrl
  A (slot 3)   Alt
  S (slot 4)   SYM
  T (slot 6)   Touch / trackpad mode

---------------------------------------------
  MODIFIERS  (sticky)
---------------------------------------------
  Shift           [^]  Uppercase
  Alt (bot-left)  [A]  Alt modifier
  SYM             [S]  Symbol layer
  CALL ON         [C]  Ctrl

  tap        = one-shot (next key only)
  hold       = continuous
  double-tap = locked (until tapped again)

---------------------------------------------
  PRIORITY CHAIN
---------------------------------------------
  keypress -> FW -> Touch -> Modifiers/SYM
           -> MOD4 -> Sway / app

  SYM runs before MOD4: when SYM is active,
  MOD4 arrows (H J K L U O N M) are blocked.

---------------------------------------------
  EXAMPLES
---------------------------------------------
  WIN tap              META (Sway launcher)
  WIN + 1..4           switch workspace
  WIN + Q              kill window
  WIN + H/J/K/L        arrow keys (terminal)
  WIN + W              F1 (help in man/vim)
  WIN + N/M            Home / End
  SYM + H              : (colon)
  SYM + G              / (slash)
  SYM + Q              # (hash)
  CTRL tap, then C     Ctrl+C  (one-shot)
  CTRL double-tap      Ctrl locked

---------------------------------------------
  SWAY
---------------------------------------------
  Mod+Return    terminal (foot)
  Mod+A         app launcher (dmenu)
  Mod+Q         kill focused window
  Mod+G         toggle fullscreen
  Mod+Space     toggle floating / tiling
  Mod+B         split horizontally
  Mod+1..4      switch workspace
  Mod+P         previous workspace
  Mod+I         next workspace
  Mod+Shift+P   move window to prev workspace
  Mod+Shift+I   move window to next workspace

  Note: Mod+H/J/K/L send bare arrow keys --
  Sway window focus requires touchpad/mouse.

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
  Ctrl+LMB  Emulate right click (Sway)
