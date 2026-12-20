#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
# Stage only tracked sources and dummy credentials, never the local secrets.h.
cp ESP32_Alexa_Home_Automation/ESP32_Alexa_Home_Automation.ino "$tmp/firmware.ino"
cp ESP32_Alexa_Home_Automation/secrets.example.h "$tmp/secrets.h"
for header in Arduino WiFi SinricPro SinricProSwitch; do
    touch "$tmp/$header.h"
done
"${CXX:-c++}" -std=c++17 -Wall -Wextra -Wno-unused-parameter -I"$tmp" tests/relay_test.cpp -o "$tmp/test"
"$tmp/test"
