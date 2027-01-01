#include "settings.h"

#include <windows.h>

#include "com_util.h"
#include "i18n.h"

namespace {

void ReadFlag(const wchar_t* name, bool& value) {
    DWORD data = 0;
    DWORD size = sizeof(data);
    const LSTATUS status = RegGetValueW(HKEY_CURRENT_USER, kSettingsKeyPath, name, RRF_RT_REG_DWORD, nullptr,
                                        &data, &size);
    if (status == ERROR_SUCCESS && size == sizeof(data)) value = data != 0;
}

void ReadDword(const wchar_t* name, unsigned long& value) {
    DWORD data = 0;
    DWORD size = sizeof(data);
    const LSTATUS status = RegGetValueW(HKEY_CURRENT_USER, kSettingsKeyPath, name, RRF_RT_REG_DWORD, nullptr,
                                        &data, &size);
    if (status == ERROR_SUCCESS && size == sizeof(data)) value = data;
}

bool WriteFlag(HKEY key, const wchar_t* name, bool value) {
    const DWORD data = value ? 1u : 0u;
    return RegSetValueExW(key, name, 0, REG_DWORD, reinterpret_cast<const BYTE*>(&data), sizeof(data)) ==
           ERROR_SUCCESS;
}

bool WriteDword(HKEY key, const wchar_t* name, unsigned long value) {
    const DWORD data = static_cast<DWORD>(value);
    return RegSetValueExW(key, name, 0, REG_DWORD, reinterpret_cast<const BYTE*>(&data), sizeof(data)) ==
           ERROR_SUCCESS;
}

}  // namespace

PreviewSettings LoadPreviewSettings() {
    SyncUiLanguagePreference();
    PreviewSettings settings;
    ReadFlag(kSettingShowGrid, settings.showGrid);
    ReadFlag(kSettingShowBBox, settings.showBBox);
    ReadFlag(kSettingShowPlate, settings.showPlate);
    ReadFlag(kSettingOverhang, settings.overhang);
    ReadFlag(kSettingWireframe, settings.wireframe);
    ReadFlag(kSettingShowEdges, settings.showEdges);
    ReadFlag(kSettingAutoRotate, settings.autoRotate);
    ReadFlag(kSettingShowInfo, settings.showInfo);
    ReadFlag(kSettingShowOpenWith, settings.showOpenWith);
    ReadFlag(kSettingPlatePreview, settings.platePreview);
    settings.uiLanguage = UiLanguagePreferenceValue();
    unsigned long preset = static_cast<unsigned long>(kDefaultPrinterPreset);
    ReadDword(kSettingPrinterPreset, preset);
    if (preset >= kPrinterSettingBase) {
        const unsigned long index = preset - kPrinterSettingBase;
        if (index <= static_cast<unsigned long>(kCustomPrinterIndex))
            settings.printerPreset = static_cast<int>(index);
        else
            settings.printerPreset = kDefaultPrinterPreset;
    } else if (preset < static_cast<unsigned long>(kLegacyPrinterPresetCount)) {
        settings.printerPreset = static_cast<int>(preset);
    } else if (preset == static_cast<unsigned long>(kLegacyPrinterPresetCount)) {
        settings.printerPreset = kCustomPrinterIndex;   // old "Custom" value
    } else {
        settings.printerPreset = kDefaultPrinterPreset;
    }
    unsigned long customX = static_cast<unsigned long>(kDefaultCustomPrinterMm);
    unsigned long customY = static_cast<unsigned long>(kDefaultCustomPrinterMm);
    unsigned long customZ = static_cast<unsigned long>(kDefaultCustomPrinterMm);
    ReadDword(kSettingCustomPrinterX, customX);
    ReadDword(kSettingCustomPrinterY, customY);
    ReadDword(kSettingCustomPrinterZ, customZ);
    auto clampValue = [](unsigned long value) {
        if (value < static_cast<unsigned long>(kMinCustomPrinterMm)) return kMinCustomPrinterMm;
        if (value > static_cast<unsigned long>(kMaxCustomPrinterMm)) return kMaxCustomPrinterMm;
        return static_cast<int>(value);
    };
    settings.customPrinterMm[0] = clampValue(customX);
    settings.customPrinterMm[1] = clampValue(customY);
    settings.customPrinterMm[2] = clampValue(customZ);
    return settings;
}

void SavePreviewSettings(const PreviewSettings& settings) {
    HKEY key = nullptr;
    const LSTATUS status = RegCreateKeyExW(HKEY_CURRENT_USER, kSettingsKeyPath, 0, nullptr,
                                           REG_OPTION_NON_VOLATILE, KEY_SET_VALUE, nullptr, &key, nullptr);
    if (status != ERROR_SUCCESS || !key) {
        DebugLog(L"Could not save settings");
        return;
    }
    bool ok = true;
    ok &= WriteFlag(key, kSettingShowGrid, settings.showGrid);
    ok &= WriteFlag(key, kSettingShowBBox, settings.showBBox);
    ok &= WriteFlag(key, kSettingShowPlate, settings.showPlate);
    ok &= WriteFlag(key, kSettingOverhang, settings.overhang);
    ok &= WriteFlag(key, kSettingWireframe, settings.wireframe);
    ok &= WriteFlag(key, kSettingShowEdges, settings.showEdges);
    ok &= WriteFlag(key, kSettingAutoRotate, settings.autoRotate);
    ok &= WriteFlag(key, kSettingShowInfo, settings.showInfo);
    ok &= WriteFlag(key, kSettingShowOpenWith, settings.showOpenWith);
    ok &= WriteFlag(key, kSettingPlatePreview, settings.platePreview);
    ok &= WriteDword(key, kSettingUiLanguage, static_cast<unsigned long>(settings.uiLanguage));
    ok &= WriteDword(key, kSettingPrinterPreset, kPrinterSettingBase + static_cast<unsigned long>(settings.printerPreset));
    ok &= WriteDword(key, kSettingCustomPrinterX, static_cast<unsigned long>(settings.customPrinterMm[0]));
    ok &= WriteDword(key, kSettingCustomPrinterY, static_cast<unsigned long>(settings.customPrinterMm[1]));
    ok &= WriteDword(key, kSettingCustomPrinterZ, static_cast<unsigned long>(settings.customPrinterMm[2]));
    RegCloseKey(key);
    if (!ok) DebugLog(L"Could not save settings");
}

void SavePreviewSetting(const wchar_t* name, bool value) {
    if (!name || !*name) return;
    HKEY key = nullptr;
    const LSTATUS status = RegCreateKeyExW(HKEY_CURRENT_USER, kSettingsKeyPath, 0, nullptr,
                                           REG_OPTION_NON_VOLATILE, KEY_SET_VALUE, nullptr, &key, nullptr);
    if (status != ERROR_SUCCESS || !key) {
        DebugLog(L"Could not save setting");
        return;
    }
    if (!WriteFlag(key, name, value)) DebugLog(L"Could not save setting");
    RegCloseKey(key);
}

void SavePreviewSettingDword(const wchar_t* name, unsigned long value) {
    if (!name || !*name) return;
    HKEY key = nullptr;
    const LSTATUS status = RegCreateKeyExW(HKEY_CURRENT_USER, kSettingsKeyPath, 0, nullptr,
                                           REG_OPTION_NON_VOLATILE, KEY_SET_VALUE, nullptr, &key, nullptr);
    if (status != ERROR_SUCCESS || !key) {
        DebugLog(L"Could not save setting");
        return;
    }
    if (!WriteDword(key, name, value)) DebugLog(L"Could not save setting");
    RegCloseKey(key);
}
