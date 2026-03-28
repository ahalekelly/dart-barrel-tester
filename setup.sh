#!/bin/bash
set -euo pipefail

if ! command -v arduino-cli &> /dev/null; then
    echo "arduino-cli not found. Install with: brew install arduino-cli"
    exit 1
fi

BOARD_URL="https://github.com/earlephilhower/arduino-pico/releases/download/global/package_rp2040_index.json"

echo "Adding board manager URL..."
arduino-cli config add board_manager.additional_urls "$BOARD_URL" 2>/dev/null || true

echo "Updating core index..."
arduino-cli core update-index

echo "Installing rp2040 core..."
arduino-cli core install rp2040:rp2040

echo "Installing FastAccelStepper library..."
arduino-cli lib install FastAccelStepper

echo ""
echo "Setup complete! Upload with:"
echo "  ./upload.sh"
echo ""
echo "Serial monitor can be used with"
echo "  ./upload.sh -m"
echo "or"
echo "  ./monitor.sh"
