# Changelog

## 0.5.5 - 2026-12-31
- Temporarily remove tap-to-history; it will return when Tessera's Plugin API supports `open_history`.

## 0.5.4 - 2026-12-16
- Document the Waveshare 4-inch ESP32-P4-86-Panel-ETH-2RO as tested hardware.

## 0.5.3 - 2026-12-16
- Update the plugin's identification and copyright details.

## 0.5.2 - 2026-12-16
- Require only plugin API 0.30 so API 0.32 firmware can install the plugin; native history still requires API 0.35.

## 0.5.1 - 2026-12-16
- Build on plugin API 0.34; open Tessera's native history only when plugin API 0.35 is available.

## 0.5.0 - 2026-12-13
- Open Tessera's native history card for the primary sensor when the tile is tapped.
- Remove the plugin's custom history chart and its Home Assistant history requests.

## 0.4.0 - 2026-12-12
- Tap the tile to open the primary sensor's history, with 1-hour, 24-hour and 1-week ranges.
- The history uses Home Assistant statistics when available and falls back to recorded sensor states.

## 0.3.0 - 2026-12-12
- Align both sensor values to a shared right edge and their units in a shared column.

## 0.2.0
- Choose independently whether each sensor value shows 0, 1, or 2 decimal places. Numeric values are rounded and always show the selected number of decimals.

## 0.1.0
- First version: show two Home Assistant sensor readings in one Tessera tile.
- Choose both sensors per tile and optionally override the primary sensor's name.
