#!/bin/sh
# Interactive welcome shown on every login shell (foot terminal)
[ -t 1 ] || return

while true; do
    cat << 'EOF'
 ╔══════════════════════════════╗
 ║         Beepy OS             ║
 ╚══════════════════════════════╝

 1) beepy-menu           system info, battery, wifi
 2) beepy-net-menu       network tools (monitor mode, captures)
 3) dosmenu              DOS games launcher
 4) cheatsheet           less /etc/cheatsheet.md

 0) terminal             exit to bash

EOF

    printf " Select [0-4]: "
    read -r choice

    case "$choice" in
        1) sudo beepy-menu ;;
        2) sudo beepy-net-menu ;;
        3) dosmenu ;;
        4) less /etc/cheatsheet.md ;;
        0) break ;;
        *) printf " Unknown option\n" ;;
    esac
done

exec /bin/bash
