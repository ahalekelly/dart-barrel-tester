#!/bin/bash
set -euo pipefail

FQBN=rp2040:rp2040:rpipico2w:os=freertos

if [[ "${1:-}" == "--uf2" ]]; then
  arduino-cli compile --upload --fqbn "$FQBN" -p UF2_Board /Users/akelly/Git/dart-barrel-tester
  shift
else
  arduino-cli compile --upload --fqbn "$FQBN" -p /dev/cu.usbmodem* /Users/akelly/Git/dart-barrel-tester
fi

if [[ "${1:-}" == "-m" || "${1:-}" == "--monitor" ]]; then
  sleep 2
  ./monitor.sh
fi
