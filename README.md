# Sensor Pair

> Show two Home Assistant sensor readings together.

Sensor Pair displays a large primary reading with its unit, a secondary reading with its unit, and the primary sensor's
name and icon. The selected entities can be different for every tile.

## Set up

1. Add **Sensor Pair** to a screen in Tessera and let the screen build.
2. In Layout, place the **Sensor Pair** tile.
3. In the tile inspector, select a primary and a secondary Home Assistant sensor.
4. Optionally enter a name override. Leave it empty to use the primary sensor's entity name.

## What it shows

- The primary value and its `unit_of_measurement`, in the largest suitable screen font.
- The secondary value and its `unit_of_measurement`.
- Independently choose 0, 1, or 2 decimal places for each value (1 by default). Numeric values are rounded and always
  show the selected number of decimal places.
- The primary sensor's name, or the optional name override.
- An icon based on the primary sensor's `icon` attribute when Tessera Pair recognizes it, otherwise its `device_class`.

The tile updates when either selected sensor changes. If a sensor is `unknown` or `unavailable`, the tile shows a
translated status instead of treating that word as a measurement.

## Good to know

- Both selectors offer Home Assistant entities in the `sensor` domain.
- Tapping the tile currently does nothing. Tap-to-history can return when Tessera's Plugin API supports `open_history`.
- The icon mapping supports common sensor classes and a set of common Material Design Icons. An arbitrary icon
  configured only in Home Assistant's entity registry may not be available to a plugin; in that case the tile falls
  back to the sensor's device class or the generic meter icon.
- The tile reads Home Assistant entity state through Tessera. It makes no network requests of its own.

## Development and tests

The plugin follows Tessera's plugin checks and preview bench. See [TESTING.md](TESTING.md) for the commands, generated
screenshots and the recommended real-screen checks.

### Real-screen test

- Tested on a Waveshare 4-inch ESP32-P4-86-Panel-ETH-2RO.
