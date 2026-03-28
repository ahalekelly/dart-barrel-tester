#!/bin/bash
set -euo pipefail

arduino-cli monitor -p /dev/cu.usbmodem* -b rp2040:rp2040:rpipico2w:os=freertos
