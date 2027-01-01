#pragma once

// printer.h — vendor / model build-volume presets and the custom printer option.
//
// Preset indices are persisted with the kPrinterSettingBase encoding (see settings.cpp), and legacy
// values from builds without that encoding are migrated. Never reorder or remove existing presets.
// The first preset is the default and keeps the behaviour existing users had before printer selection.
//
// The UI shows build volumes only (not model names), grouped by vendor and deduplicated per vendor.
// The model names below are provenance notes for the compiled figures; they are not displayed.
//
// Build volumes are the manufacturers' published X × Y × Z figures (mm). Sources include:
//   Creality product/support pages (K1 Max, K1/K1C/K1 SE, K2 Plus, Ender-3 V3 SE/KE/Plus, Ender-5 S1)
//   Bambu Lab Wiki (X1 Carbon, P1S, A1, A1 mini, H2D)
//   Prusa Knowledge Base (MK4/MK4S, CORE One, MINI+, XL)
//   Elegoo product pages (Neptune 4 Pro/Plus/Max, Centauri Carbon)
//   Anycubic product pages (Kobra 3, Kobra 2 Pro, Kobra 2 Max)
//   QIDI product comparison (X-Max 3, X-Plus 3, Q1 Pro)
//   Voron 2.4 standard configurations (250 / 300 / 350 mm)
// Always double-check a value against the manufacturer when it matters; any printer not listed can be
// entered through the Custom option.

#include <algorithm>
#include <cstddef>
#include <string>

struct PrinterVendor {
    const wchar_t* id;
    const wchar_t* name;
};

inline constexpr PrinterVendor kPrinterVendors[] = {
    {L"creality", L"Creality"},
    {L"bambu-lab", L"Bambu Lab"},
    {L"prusa", L"Prusa"},
    {L"elegoo", L"Elegoo"},
    {L"anycubic", L"Anycubic"},
    {L"qidi", L"QIDI"},
    {L"voron", L"Voron"},
};

inline constexpr int kPrinterVendorCount = static_cast<int>(sizeof(kPrinterVendors) / sizeof(kPrinterVendors[0]));

struct PrinterPreset {
    int vendor;            // index into kPrinterVendors
    const wchar_t* id;     // stable identifier (documentation / future migration)
    const wchar_t* name;   // model name (not translated)
    float sizeX;           // build volume, millimetres
    float sizeY;
    float sizeZ;
};

// Grouped by vendor, in the order shown in the menu. Models of the same vendor with the same X/Y/Z
// build volume share ONE option (e.g. Creality 220×220×250, Bambu Lab 256×256×256).
// The preset index is persisted: only APPEND new options (never reorder or remove existing ones).
inline constexpr PrinterPreset kPrinterPresets[] = {
    // Creality
    {0, L"creality-k1-max", L"K1 Max", 300.0f, 300.0f, 300.0f},
    {0, L"creality-220-220-250", L"K1 / K1C / K1 SE / Ender-3 V3 SE", 220.0f, 220.0f, 250.0f},
    {0, L"creality-k2-plus", L"K2 Plus", 350.0f, 350.0f, 350.0f},
    {0, L"creality-ender-3-v3-ke", L"Ender-3 V3 KE", 220.0f, 220.0f, 240.0f},
    {0, L"creality-ender-3-v3-plus", L"Ender-3 V3 Plus", 300.0f, 300.0f, 330.0f},
    {0, L"creality-ender-5-s1", L"Ender-5 S1", 220.0f, 220.0f, 280.0f},
    // Bambu Lab
    {1, L"bambu-lab-h2d", L"H2D / H2D Pro", 350.0f, 320.0f, 325.0f},
    {1, L"bambu-lab-256-256-256", L"A1 / P1P / P1S / P2S / X1 / X1 Carbon / X1E", 256.0f, 256.0f, 256.0f},
    {1, L"bambu-lab-a1-mini", L"A1 mini", 180.0f, 180.0f, 180.0f},
    {1, L"bambu-lab-256-256-260", L"P3C / X2D", 256.0f, 256.0f, 260.0f},
    {1, L"bambu-lab-330-320-325", L"A2L / H2C / H3C", 330.0f, 320.0f, 325.0f},
    {1, L"bambu-lab-h2s", L"H2S", 340.0f, 320.0f, 340.0f},
    // Prusa
    {2, L"prusa-mk4", L"MK4 / MK4S", 250.0f, 210.0f, 220.0f},
    {2, L"prusa-core-one", L"CORE One", 250.0f, 220.0f, 270.0f},
    {2, L"prusa-mini", L"MINI+", 180.0f, 180.0f, 180.0f},
    {2, L"prusa-xl", L"XL", 360.0f, 360.0f, 360.0f},
    // Elegoo
    {3, L"elegoo-neptune-4-pro", L"Neptune 4 Pro", 225.0f, 225.0f, 265.0f},
    {3, L"elegoo-neptune-4-plus", L"Neptune 4 Plus", 320.0f, 320.0f, 385.0f},
    {3, L"elegoo-neptune-4-max", L"Neptune 4 Max", 420.0f, 420.0f, 480.0f},
    {3, L"elegoo-centauri-carbon", L"Centauri Carbon", 256.0f, 256.0f, 256.0f},
    // Anycubic
    {4, L"anycubic-kobra-3", L"Kobra 3", 250.0f, 250.0f, 260.0f},
    {4, L"anycubic-kobra-2-pro", L"Kobra 2 Pro", 250.0f, 220.0f, 220.0f},
    {4, L"anycubic-kobra-2-max", L"Kobra 2 Max", 420.0f, 420.0f, 500.0f},
    // QIDI
    {5, L"qidi-x-max-3", L"X-Max 3", 325.0f, 325.0f, 315.0f},
    {5, L"qidi-x-plus-3", L"X-Plus 3", 280.0f, 280.0f, 270.0f},
    {5, L"qidi-q1-pro", L"Q1 Pro", 245.0f, 245.0f, 240.0f},
    // Voron (standard configurations)
    {6, L"voron-2-4-250", L"2.4 (250 mm)", 250.0f, 250.0f, 250.0f},
    {6, L"voron-2-4-300", L"2.4 (300 mm)", 300.0f, 300.0f, 300.0f},
    {6, L"voron-2-4-350", L"2.4 (350 mm)", 350.0f, 350.0f, 350.0f},
};

inline constexpr int kPrinterPresetCount = static_cast<int>(sizeof(kPrinterPresets) / sizeof(kPrinterPresets[0]));
inline constexpr int kCustomPrinterIndex = kPrinterPresetCount;
inline constexpr int kDefaultPrinterPreset = 0;   // Creality K1 Max: backwards-compatible default
// Registry encoding for PrinterPreset: new builds write kPrinterSettingBase + index. Older builds wrote the bare
// index (0..25 presets, 26 = custom); LoadPreviewSettings migrates those values.
inline constexpr unsigned long kPrinterSettingBase = 1000;
inline constexpr int kLegacyPrinterPresetCount = 26;
inline constexpr int kMinCustomPrinterMm = 10;
inline constexpr int kMaxCustomPrinterMm = 5000;
inline constexpr int kDefaultCustomPrinterMm = 300;

inline int PrinterPresetCountForVendor(int vendor) {
    int count = 0;
    for (const PrinterPreset& preset : kPrinterPresets)
        if (preset.vendor == vendor) ++count;
    return count;
}

// Global preset index of the ordinal-th model of a vendor, ordered largest build volume first for display;
// -1 if out of range. Preset indices themselves are never reordered, so saved choices stay stable.
inline int PrinterPresetIndexForVendor(int vendor, int ordinal) {
    int indices[kPrinterPresetCount] = {};
    int count = 0;
    for (int i = 0; i < kPrinterPresetCount; ++i) {
        if (kPrinterPresets[i].vendor == vendor) indices[count++] = i;
    }
    std::sort(indices, indices + count, [](int a, int b) {
        const PrinterPreset& left = kPrinterPresets[a];
        const PrinterPreset& right = kPrinterPresets[b];
        if (left.sizeX != right.sizeX) return left.sizeX > right.sizeX;
        if (left.sizeY != right.sizeY) return left.sizeY > right.sizeY;
        if (left.sizeZ != right.sizeZ) return left.sizeZ > right.sizeZ;
        return a < b;
    });
    return (ordinal >= 0 && ordinal < count) ? indices[ordinal] : -1;
}

struct PrinterVolume {
    bool custom = false;
    const wchar_t* vendor = nullptr;   // preset vendor; empty for the custom option
    const wchar_t* name = nullptr;     // preset model; empty for the custom option
    float x = 300.0f;
    float y = 300.0f;
    float z = 300.0f;
};

inline int ClampCustomPrinterMm(int value) {
    if (value < kMinCustomPrinterMm) return kMinCustomPrinterMm;
    if (value > kMaxCustomPrinterMm) return kMaxCustomPrinterMm;
    return value;
}

inline PrinterVolume ResolvePrinterVolume(int preset, const int customSizeMm[3]) {
    PrinterVolume volume;
    if (preset >= 0 && preset < kPrinterPresetCount) {
        const PrinterPreset& p = kPrinterPresets[preset];
        volume.vendor = kPrinterVendors[p.vendor].name;
        volume.name = p.name;
        volume.x = p.sizeX;
        volume.y = p.sizeY;
        volume.z = p.sizeZ;
        return volume;
    }
    volume.custom = true;
    volume.vendor = L"";
    volume.name = L"";
    volume.x = static_cast<float>(customSizeMm ? ClampCustomPrinterMm(customSizeMm[0]) : kDefaultCustomPrinterMm);
    volume.y = static_cast<float>(customSizeMm ? ClampCustomPrinterMm(customSizeMm[1]) : kDefaultCustomPrinterMm);
    volume.z = static_cast<float>(customSizeMm ? ClampCustomPrinterMm(customSizeMm[2]) : kDefaultCustomPrinterMm);
    return volume;
}

// "300 × 300 × 300 mm" (build volume; whole millimetres, so no locale-dependent separators are needed).
inline std::wstring PrinterDimensionsText(const PrinterVolume& printer) {
    auto whole = [](float value) { return std::to_wstring(static_cast<int>(value >= 0.0f ? value + 0.5f : value - 0.5f)); };
    return whole(printer.x) + L" × " + whole(printer.y) + L" × " + whole(printer.z) + L" mm";
}
