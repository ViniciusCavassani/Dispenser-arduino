#!/bin/sh
# Executa o próprio sketch no computador, sem instalar as bibliotecas da placa.
set -eu
cd "$(dirname "$0")"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
for lib in Wire RTClib LiquidCrystal_I2C Keypad WiFi ESP32Servo Preferences; do
    : > "$tmp/$lib.h"
done
"${CXX:-g++}" -std=c++11 -Wall -Wextra -Werror -I"$tmp" dispenser.cpp -o "$tmp/dispenser"
"$tmp/dispenser"
