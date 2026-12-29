#!/bin/sh
set -eu
cd "$(dirname "$0")/../.."
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
# The shim supplies the board functions used by the counter.
touch "$work/Arduino.h" "$work/GateImprov.h" "$work/WiFi.h"
"${CXX:-c++}" -std=c++17 -Wall -Wextra -Werror -I"$work" -Itests/rest-api \
  -Ifirmware/OpenGate/src -Igates/bench-counter/src \
  tests/rest-api/handlers.cpp firmware/OpenGate/src/PrinterTextForm.cpp -o "$work/check"
"$work/check"
echo "Counter and printer HTTP handlers passed."
"${CXX:-c++}" -std=c++17 -Wall -Wextra -Werror -I"$work" \
  -Ifirmware/OpenGate/src -Igates/samsung-ml1640/src tests/rest-api/ml1640.cpp -o "$work/ml1640"
"$work/ml1640"
echo "Samsung ML-1640 setup and printer selection passed."
"${CXX:-c++}" -std=c++17 -Wall -Wextra -Werror -I"$work" -Itests/rest-api \
  -Ifirmware/UsbInstrument/src -Igates/neewer-pl81-pro/src \
  tests/rest-api/pl81.cpp -o "$work/pl81"
"$work/pl81"
echo "PL81 PRO USB and HTTP handlers passed."
"${CXX:-c++}" -std=c++17 -Wall -Wextra -Werror -I"$work" -Itests/rest-api \
  -Igates/usb-power-switch/src tests/rest-api/power.cpp -o "$work/power"
"$work/power"
echo "USB Power Switch GPIO and HTTP handlers passed."
