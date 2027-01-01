# SquarePeek

Free STL and 3MF thumbnails and a 3D preview pane for Windows File Explorer (Windows 10/11, x64). A lightweight
STL viewer for 3D printing: see a part's real size at a glance, on a measuring plate with its dimensions and an
approximate print weight. Works alongside Creality Print, OrcaSlicer, Bambu Studio, Cura and PrusaSlicer.

[Türkçe](README.tr.md)

![SquarePeek preview pane: a bracket on the measuring grid with dimensions and print weight](docs/preview.gif)

## Features

- **Rotatable 3D preview** in Explorer's preview pane (`Alt+P`), drawn with Direct3D 11. Z up, model rests on the plate.
- **Measuring plate**: 10 mm grid starting at the model's corner, the selected printer's build plate outline, a
  bounding box with X / Y / Z dimensions, and a "does not fit" warning against that printer's build volume.
  With **Build plate** on, the grid fills each plate outline up to its border; in a multi-plate whole-model view
  every plate gets its own grid and the gaps between plates stay empty.
- **Printer profiles**: pick a vendor, then a build volume (Creality, Bambu Lab, Prusa, Elegoo, Anycubic, QIDI,
  Voron). Only the deduplicated X/Y/Z build volumes are listed—model names are not shown. A **Custom** option
  accepts any X / Y / Z from 10 to 5000 mm. Build volumes are the manufacturers' published figures; see
  `src/printer.h`.
- **Info line**: file name, triangle/object count, open-edge warnings, plate fit and grid legend.
- **Overhangs** (faces steeper than 45°), CAD-style **feature edges** and **wireframe**.
- **Open with** bar: the apps that can open the file (Creality Print, FreeCAD, Cura, …) as one-click buttons.
- **3MF** packages from Creality Print, OrcaSlicer and Bambu Studio (components, transforms, units).
- **3MF print plates**: reads `Metadata/model_settings.config` from Bambu Studio / OrcaSlicer packages. Enable
  the **Plates** button left of the settings gear to show one plate at a time, with previous/next buttons and the
  plate name/count. The previous/next bar is only shown when the package has more than one plate. Packages without
  plate metadata automatically stay in whole-model mode. With plate preview off, **Build plate** (`P`) draws one
  bed outline at each plate's own position, and the fit check is done per plate instead of against the bounding
  box of the whole combined multi-plate layout. The printer-volume text is shown green when it fits and red when
  it does not (the colour is the verdict; no extra status words).
- **UI languages**: English, Turkish and Simplified Chinese (`zh-Hans`). Choose **Language** in settings
  (System / English / Türkçe / 简体中文); the choice is remembered. By default it follows the Windows display
  language. Set `STLPREVIEW_LANG=tr|en|zh` to override. Settings, including the selected printer and custom
  sizes, are remembered.
- **Double-click is not changed**: your slicer still opens the file.

## Install

Download `SquarePeek-Setup-1.2.0.exe` from [Releases](../../releases) and run it (one UAC prompt).

- The installer is unsigned, so SmartScreen may warn: **More info → Run anyway**.
- The first preview after installing can take a few seconds while Windows Defender scans the new files.
- Existing thumbnail / preview handlers (e.g. Creality Print's) are backed up and restored on uninstall.
- Uninstall from **Settings → Apps → Installed apps**.

## Printer build volume

Click the printer row in the settings panel (gear, top right) to choose **vendor → model**, or choose **Custom** and
click each of the X / Y / Z values: type whole millimetres (10–5000) and press `Enter` (`Esc` cancels).
The build plate outline and the fit check use the selected printer. `P` shows or hides the plate outline; the
"does not fit" warning is always shown when the model exceeds the selected volume in X, Y or Z.

The built-in list shows only build volumes, grouped by vendor and deduplicated inside each vendor.
All dimensions are in millimetres and come from manufacturers' public specifications (links and notes are in
[`docs/printer-profiles.md`](docs/printer-profiles.md) and `src/printer.h`). Always confirm a printer's exact
usable volume with its manufacturer—the Custom option covers any machine that is missing or has a different
profile.

## Shortcuts

Click the preview once, then press `H` to show the controls that are not already listed in the settings panel
(mouse gestures, `Enter`, and how to reach settings or this help).

| Key / mouse | Action | Key | Action |
|---|---|---|---|
| Left drag | Rotate | `G` | Grid |
| Right / middle drag | Pan | `B` | Bounding box and dimensions |
| Wheel | Zoom | `P` | Build plate (selected printer) |
| Double-click | Reset view | `O` | Overhangs |
| `0` | Isometric | `E` / `W` | Edges / wireframe |
| `1`–`6` | Front, back, left, right, top, bottom | `R` | Auto-rotate |
| `Enter` | Open with default app | `I` / `A` | Info text / open-with bar |
| `C` | Copy size to clipboard | `H` | Help |

## Known limitations

- Plate preview depends on the slicer's optional metadata (`Metadata/model_settings.config`); other 3MF packages
  without that metadata are shown as one combined model.

## Build

Needs Visual Studio 2022 (C++ desktop workload, Windows SDK) and CMake 3.20+.

```
build.cmd              build into build\bin\Release
make-installer.cmd     build + installer into dist\ (needs NSIS 3)
build\bin\Release\stlprev-test.exe selftest
```

### One-click local package + install

For repeated local testing, double-click `package-install-local.cmd` (or run it from a terminal). It:

1. builds the Release binaries with Visual Studio 2022 Build Tools, CMake and Ninja;
2. packages `dist\SquarePeek-Setup-<version>.exe` with NSIS 3;
3. installs the build machine-wide to `C:\Program Files\STLPreview` (UAC prompt);
4. restarts `prevhost` so Explorer loads the new DLL and verifies the installed DLL hash.

Optional flags: `-NoPause` (do not wait for Enter), `-NoInstall` (build + package only), `-Installer`
(install through the generated setup instead of the developer install path). Build/package logs are in `build\`.

For a developer install without the installer: `install-machine.cmd` / `uninstall-machine.cmd`.
`stlprev-setup status` shows which handler Explorer actually uses.

## How it works

`STLPreview.dll` implements `IThumbnailProvider` and `IPreviewHandler`. Setup writes the two COM classes and the
`.stl` / `.3mf` `shellex` handler links under `HKLM\Software\Classes`, plus the extensions' ProgIDs
(e.g. `stl_cxsw`), because the shell picks the ProgID's handler first. ProgID defaults, `UserChoice` and
`OpenWithProgids` are never touched. Replaced handler values are saved in `HKLM\Software\STLPreview\ShellexBackup`
and written back on uninstall, only where the value still points to SquarePeek.

No network access, no telemetry; files are only read.

## License

MIT, see [LICENSE](LICENSE). Based on [DMarkovIT/thumbnail-stl](https://github.com/DMarkovIT/thumbnail-stl) (MIT).
The ZIP inflate implementation uses [miniz](https://github.com/richgel999/miniz) (MIT); see
`src/third_party/miniz/LICENSE`.
