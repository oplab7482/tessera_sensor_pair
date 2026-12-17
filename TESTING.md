# Testing

This plugin uses the official Tessera plugin checks and preview bench. The bench builds the plugin with Tessera's
firmware, renders each offered tile size in light and dark themes, and reports layout and text findings.

## Requirements

- The `tessera-plugins` repository cloned beside this plugin repository.
- Python 3 and PyYAML for the manifest check.
- WSL 2, a C++ compiler, SDL2 and Git for the preview bench on Windows. The official preview script launches its Linux
  build in WSL 2.

## Run the official checks

From the parent folder that contains both `tessera-plugins` and `tessera_sensor_pair`, run the manifest check in
PowerShell:

```powershell
py -3 tessera-plugins\tools\check.py tessera_sensor_pair
```

For the preview bench on Windows, run these from a WSL terminal in this plugin directory:

```bash
python3 ../tessera-plugins/tools/preview.py --setup   # once
python3 ../tessera-plugins/tools/preview.py . --strict
```

The preview creates `.preview/overview.png`, individual tile screenshots and `.preview/summary.json`. Check the
smallest and largest screens, both themes, and all findings. A strict run should finish without warnings.

After a clean preview, generate the Plugins-page image from those captures, also in WSL:

```bash
python3 ../tessera-plugins/tools/store_image.py . --from .preview
```

## Recommended screen checks

The official guide considers a plugin complete only after it has run on a real screen. Where hardware is available,
check a small and a large screen, light and dark themes, changes to both selected entities, 0/1/2 decimal places for
each value, rounding, a text-valued sensor, unavailable/unknown states, and an empty name override versus a custom one.
The preview bench is a rendered firmware test, not a substitute for testing the physical display.
