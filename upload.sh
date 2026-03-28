#!/bin/bash
set -euo pipefail

arduino-cli compile --upload --fqbn rp2040:rp2040:rpipico2w:os=freertos -p /dev/cu.usbmodem* /Users/akelly/Git/dart-barrel-tester

if [[ "${1:-}" == "-m" || "${1:-}" == "--monitor" ]]; then
  sleep 2
  ./monitor.sh
fi
