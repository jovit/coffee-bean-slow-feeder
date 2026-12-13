#!/bin/sh
# Rebuilds the PDF build guide from docs/index.html using Google Chrome (macOS path shown).
cd "$(dirname "$0")"
CHROME="${CHROME:-/Applications/Google Chrome.app/Contents/MacOS/Google Chrome}"
"$CHROME" --headless=new --disable-gpu --no-pdf-header-footer --run-all-compositor-stages-before-draw \
  --virtual-time-budget=10000 --print-to-pdf="../Coffee_Bean_Slow_Feeder_Build_Guide.pdf" "file://$PWD/index.html"
