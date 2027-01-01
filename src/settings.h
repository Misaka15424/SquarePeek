#pragma once

// settings.h — preview window settings (F8). Owned by the "preview" unit (implementation: settings.cpp).
// Stored at HKEY_CURRENT_USER\Software\AppDataLow\Software\STLPreview\Settings, one REG_DWORD per field
// (0 / 1). Explorer starts the preview host at low integrity level; under HKCU that level can only write to
// Software\AppDataLow. Value names are the constants below; DO NOT CHANGE THEM.

#include <algorithm>
#include <cmath>
#include <utility>
#include <vector>

#include "renderer.h"
#include "printer.h"

inline constexpr wchar_t kSettingsKeyPath[] = L"Software\\AppDataLow\\Software\\STLPreview\\Settings";
inline constexpr wchar_t kSettingShowGrid[] = L"ShowGrid";
inline constexpr wchar_t kSettingShowBBox[] = L"ShowBBox";
inline constexpr wchar_t kSettingShowPlate[] = L"ShowPlate";
inline constexpr wchar_t kSettingOverhang[] = L"ShowOverhang";
inline constexpr wchar_t kSettingWireframe[] = L"Wireframe";
inline constexpr wchar_t kSettingAutoRotate[] = L"AutoRotate";
inline constexpr wchar_t kSettingShowInfo[] = L"ShowInfo";
inline constexpr wchar_t kSettingShowEdges[] = L"ShowEdges";
inline constexpr wchar_t kSettingShowOpenWith[] = L"ShowOpenWith";
inline constexpr wchar_t kSettingPlatePreview[] = L"PlatePreview";
inline constexpr wchar_t kSettingPrinterPreset[] = L"PrinterPreset";
inline constexpr wchar_t kSettingCustomPrinterX[] = L"CustomPrinterX";
inline constexpr wchar_t kSettingCustomPrinterY[] = L"CustomPrinterY";
inline constexpr wchar_t kSettingCustomPrinterZ[] = L"CustomPrinterZ";

struct PreviewSettings {
    bool showGrid = true;      // G
    bool showBBox = true;      // B
    bool showPlate = false;    // P
    bool overhang = false;     // O
    bool wireframe = false;    // W
    bool showEdges = true;     // E
    bool autoRotate = true;    // R
    bool showInfo = true;      // I
    bool showOpenWith = true;  // A: "Open with" bar (preview pane only)
    bool platePreview = false; // 3MF: show one print plate at a time instead of the whole model
    int uiLanguage = 0;        // UiLanguagePreference: 0 system, 1 English, 2 Turkish, 3 Simplified Chinese
    // Selected build volume: index into kPrinterPresets, or kCustomPrinterIndex for the custom X/Y/Z.
    int printerPreset = kDefaultPrinterPreset;
    int customPrinterMm[3] = {kDefaultCustomPrinterMm, kDefaultCustomPrinterMm, kDefaultCustomPrinterMm};
};

inline bool operator==(const PreviewSettings& a, const PreviewSettings& b) {
    return a.showGrid == b.showGrid && a.showBBox == b.showBBox && a.showPlate == b.showPlate &&
           a.overhang == b.overhang && a.wireframe == b.wireframe && a.showEdges == b.showEdges &&
           a.autoRotate == b.autoRotate && a.showInfo == b.showInfo && a.showOpenWith == b.showOpenWith &&
           a.platePreview == b.platePreview && a.uiLanguage == b.uiLanguage &&
           a.printerPreset == b.printerPreset && a.customPrinterMm[0] == b.customPrinterMm[0] &&
           a.customPrinterMm[1] == b.customPrinterMm[1] && a.customPrinterMm[2] == b.customPrinterMm[2];
}

inline bool operator!=(const PreviewSettings& a, const PreviewSettings& b) {
    return !(a == b);
}

// Reads from the registry. If the key or a value is missing / not REG_DWORD, that field keeps its default.
// Never fails, never writes anything.
PreviewSettings LoadPreviewSettings();

// Writes all fields (creates the key if missing). Errors are silently ignored (DebugLog only).
void SavePreviewSettings(const PreviewSettings& settings);

// Writes a SINGLE value only (name: one of the kSetting* constants). The preview uses this so stale values
// don't overwrite other settings changed by another preview window open at the same time.
void SavePreviewSetting(const wchar_t* name, bool value);

// Writes a SINGLE numeric value only (e.g. the selected printer preset or a custom size in mm).
void SavePreviewSettingDword(const wchar_t* name, unsigned long value);

// Converts settings to render options. dpiScale = dpi / 96.
inline RenderOptions MakeRenderOptions(const PreviewSettings& settings, float dpiScale) {
    RenderOptions options;
    options.showGrid = settings.showGrid;
    options.fineGrid = true;
    options.showBBox = settings.showBBox;
    options.showPlate = settings.showPlate;
    const PrinterVolume printer = ResolvePrinterVolume(settings.printerPreset, settings.customPrinterMm);
    options.plateSizeX = printer.x;
    options.plateSizeY = printer.y;
    options.overhang = settings.overhang;
    options.wireframe = settings.wireframe;
    options.showEdges = settings.showEdges;
    options.lineScale = dpiScale > 0.0f ? dpiScale : 1.0f;
    options.stableFit = true;  // don't zoom in and out on its own while rotating
    return options;
}

// Multi-plate 3MF in whole-model mode (plate preview off): draw every plate's own build-plate outline at its
// position in the slicer's shared scene, each sized to the selected printer, so the plate division stays visible.
// Single-plate loads and packages without a plate layout keep the normal single centred plate.
inline void ApplyPlateOutlines(RenderOptions& options, const PreviewSettings& settings, const Mesh& mesh) {
    if (!settings.showPlate || settings.platePreview) return;
    if (mesh.plateIndex >= 0 || mesh.plates.size() <= 1) return;
    const float sizeX = std::max(options.plateSizeX, 1.0f);
    const float sizeY = std::max(options.plateSizeY, 1.0f);
    std::vector<PlateOutline> outlines;
    outlines.reserve(mesh.plates.size());
    for (const ModelPlate& plate : mesh.plates) {
        if (!plate.hasBed) return;   // unknown layout: fall back to the old single centred outline
        const double cx = (plate.bed[0] + plate.bed[2]) * 0.5;
        const double cy = (plate.bed[1] + plate.bed[3]) * 0.5;
        if (!std::isfinite(cx) || !std::isfinite(cy)) return;
        PlateOutline outline;
        outline.minX = static_cast<float>(cx) - sizeX * 0.5f;
        outline.minY = static_cast<float>(cy) - sizeY * 0.5f;
        outline.maxX = outline.minX + sizeX;
        outline.maxY = outline.minY + sizeY;
        outlines.push_back(outline);
    }
    options.plateOutlines = std::move(outlines);
}
