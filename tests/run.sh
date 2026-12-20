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
build() {
    "${CXX:-c++}" -std=c++17 -Wall -Wextra -Werror -Wno-unused-parameter \
        -I"$tmp" "$@" -o "$tmp/run"
}

cp "$tmp/secrets.h" "$tmp/template"
sed 's/"YOUR_/"mock_/' "$tmp/template" > "$tmp/secrets.h"
if [ "${1:-}" = demo ]; then
    shift
    build tests/demo.cpp
    "$tmp/run" "$@"
    exit 0
fi

build tests/relay_test.cpp
"$tmp/run"
echo "Checking unchanged template"
cp "$tmp/template" "$tmp/secrets.h"
build -DINVALID_SETTINGS tests/relay_test.cpp
"$tmp/run"
echo "Checking duplicate switch IDs"
sed -e 's/"YOUR_/"mock_/' -e 's/"mock_FAN_ID"/"mock_LIGHT1_ID"/' "$tmp/template" > "$tmp/secrets.h"
build -DINVALID_SETTINGS tests/relay_test.cpp
"$tmp/run"
