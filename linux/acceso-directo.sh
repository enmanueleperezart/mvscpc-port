#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-only
# Pone el juego en el menú de aplicaciones de tu escritorio. Con --quitar, lo saca. Si mueves la carpeta, repítelo.
set -eu
AQUI=$(cd "$(dirname "$0")" && pwd)
MENU="${XDG_DATA_HOME:-$HOME/.local/share}/applications"
if [ "${1:-}" = --quitar ]; then rm -f "$MENU/mvscpc.desktop"; echo "Quitado del menú."; exit 0; fi
mkdir -p "$MENU"
# (el juego cambia este icono por el de tu ROM la primera vez que la lee)
DATOS="${XDG_DATA_HOME:-$HOME/.local/share}/Marvel vs Capcom PC"
mkdir -p "$DATOS"
[ -f "$DATOS/icon.png" ] || cp "$AQUI/icon.png" "$DATOS/icon.png"
cat > "$MENU/mvscpc.desktop" <<FIN
[Desktop Entry]
Type=Application
Name=Marvel vs Capcom
Exec="$AQUI/Marvel vs Capcom"
Icon=$DATOS/icon.png
Categories=Game;ArcadeGame;
Terminal=false
FIN
echo "Listo: busca «Marvel vs Capcom» en el menú de aplicaciones."
