#!/bin/sh
set -eu

cd "$(dirname "$0")"

make clean
make

rm -rf MouseGesto.app
mkdir -p MouseGesto.app/Contents/MacOS
cp mouse-gesto MouseGesto.app/Contents/MacOS/mouse-gesto
cp Info.plist MouseGesto.app/Contents/Info.plist
codesign --force --deep --sign - --identifier com.nelson.mouse-gesto MouseGesto.app

rm -rf /Applications/MouseGesto.app
cp -R MouseGesto.app /Applications/MouseGesto.app

mkdir -p "$HOME/Library/LaunchAgents"
cp com.nelson.mouse-gesto.plist "$HOME/Library/LaunchAgents/"
launchctl bootout "gui/$(id -u)/com.nelson.mouse-gesto" 2>/dev/null || true
launchctl bootstrap "gui/$(id -u)" "$HOME/Library/LaunchAgents/com.nelson.mouse-gesto.plist"
open /Applications/MouseGesto.app

echo "MouseGesto instalado."
echo "Autorize MouseGesto em Ajustes do Sistema > Privacidade e Seguranca >"
echo "Monitoramento de Entrada e Controle de Dispositivos e Acesso a Dados."
