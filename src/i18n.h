#pragma once

// i18n.h — UI language selection and text lookup.
//
// Supported languages: English (en), Turkish (tr) and Simplified Chinese (zh-Hans).
// The language is chosen once per process:
//   1. STLPREVIEW_LANG=tr|en|zh (also zh-cn, zh-hans) always wins (tests / shortcuts).
//   2. Otherwise the Windows display language decides: Turkish -> tr, Simplified Chinese -> zh,
//      everything else falls back to English.
//
// Adding another language only needs a new enum value, a locale name, detection and a dictionary
// entry in i18n.cpp. Call sites use the English text as the lookup key:
//     L10n(L"Türkçe metin", L"English text")
// English is returned as-is when a key has no entry in the selected language.

#include <windows.h>

#include <string>

enum class UiLanguage {
    English,
    Turkish,
    SimplifiedChinese,
};

UiLanguage CurrentUiLanguage();

// BCP 47 name for DirectWrite (also selects the CJK fallback font).
const wchar_t* UiLocaleName();

// Turkish or English text depending on the UI language; Simplified Chinese is looked up by English key.
const wchar_t* L10n(const wchar_t* tr, const wchar_t* en);

inline bool UiTurkish() {
    return CurrentUiLanguage() == UiLanguage::Turkish;
}

inline bool UiChinese() {
    return CurrentUiLanguage() == UiLanguage::SimplifiedChinese;
}
