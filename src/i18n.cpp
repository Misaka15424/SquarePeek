#include "i18n.h"

#include <atomic>
#include <cwchar>
#include <string_view>
#include <unordered_map>

namespace {

struct ZhEntry {
    const wchar_t* en;
    const wchar_t* zh;
};

// English text is the stable lookup key. Keep entries sorted by key for readability.
constexpr ZhEntry kZhHans[] = {
    {L" · default (Enter)", L" · 默认 (Enter)"},
    {L" (mesh not closed)", L"（网格未闭合）"},
    {L" size", L" 种尺寸"},
    {L" sizes", L" 种尺寸"},
    {L" shown)", L" 个已显示)"},
    {L" triangles", L" 个三角形"},
    {L" triangle", L" 个三角形"},
    {L" objects", L" 个对象"},
    {L"Auto-rotate", L"自动旋转"},
    {L"Back", L"后"},
    {L"Back to printers", L"返回打印机列表"},
    {L"Back to settings", L"返回设置"},
    {L"Bounding box", L"包围盒"},
    {L"Bounding box & dimensions", L"包围盒与尺寸"},
    {L"Bottom", L"底"},
    {L"Build plate", L"打印平台"},
    {L"Click a value, type the size in mm, then press Enter.", L"点击数值，输入毫米尺寸，然后按 Enter。"},
    {L"Copied: ", L"已复制："},
    {L"Copy size", L"复制尺寸"},
    {L"Could not open the Open with dialog", L"无法打开“打开方式”对话框"},
    {L"Could not open the clipboard", L"无法打开剪贴板"},
    {L"Could not open: ", L"无法打开："},
    {L"Could not open: file path unknown", L"无法打开：未知文件路径"},
    {L"Custom", L"自定义"},
    {L"Custom build volume", L"自定义成型体积"},
    {L"Double-click", L"双击"},
    {L"Edge lines", L"边缘线"},
    {L"Enter a value from 10 to 5000 mm", L"请输入 10 到 5000 之间的数值（mm）"},
    {L"Front", L"前"},
    {L"Grid", L"网格"},
    {L"Grid (measuring plate)", L"网格（测量底板）"},
    {L"Grid: ", L"网格："},
    {L"H: help", L"H：帮助"},
    {L"Iso", L"等轴测"},
    {L"Info text", L"信息文字"},
    {L"Language", L"语言"},
    {L"Left", L"左"},
    {L"Left drag", L"左键拖动"},
    {L"Loading…", L"正在加载…"},
    {L"Open edges: ", L"开放边："},
    {L"Open with another program…", L"用其他程序打开…"},
    {L"Open with:", L"打开方式："},
    {L"Open-with bar", L"打开方式栏"},
    {L"Opening: ", L"正在打开："},
    {L"Overhangs", L"悬垂面"},
    {L"Next", L"下一盘"},
    {L"Plate preview", L"分盘预览"},
    {L"Plates", L"分盘"},
    {L"On", L"开"},
    {L"Off", L"关"},
    {L"Prev", L"上一盘"},
    {L"Printer", L"打印机"},
    {L"Printer build volume", L"打印机成型体积"},
    {L"Printer: ", L"打印机："},
    {L"Red: overhangs (steeper than 45°)", L"红色：悬垂面（陡于 45°）"},
    {L"Right", L"右"},
    {L"Right / middle drag", L"右键 / 中键拖动"},
    {L"Settings", L"设置"},
    {L"Select printer", L"选择打印机"},
    {L"Shortcuts", L"快捷键"},
    {L"System", L"跟随系统"},
    {L"This file can't be previewed", L"无法预览此文件"},
    {L"Top", L"顶"},
    {L"Type mm, Enter to apply", L"输入毫米数，按 Enter 应用"},
    {L"View (0–6)", L"视图 (0–6)"},
    {L"View: ", L"视图："},
    {L"Volume: ", L"体积："},
    {L"Wheel", L"滚轮"},
    {L"Wireframe", L"线框"},
    {L"auto-rotate", L"自动旋转"},
    {L"back", L"后"},
    {L"bottom", L"底"},
    {L"bounding box and dimensions", L"包围盒与尺寸"},
    {L"build plate", L"打印平台"},
    {L"copy size to clipboard", L"复制尺寸到剪贴板"},
    {L"default", L"默认"},
    {L"default program", L"默认程序"},
    {L"edge lines", L"边缘线"},
    {L"front", L"前"},
    {L"front / back", L"前 / 后"},
    {L"grid (measuring plate)", L"网格（测量底板）"},
    {L"info text", L"信息文字"},
    {L"isometric", L"等轴测"},
    {L"isometric view", L"等轴测视图"},
    {L"left", L"左"},
    {L"left / right", L"左 / 右"},
    {L"off", L"关"},
    {L"on", L"开"},
    {L"open with default program", L"用默认程序打开"},
    {L"open-with bar", L"打开方式栏"},
    {L"overhangs", L"悬垂面"},
    {L"pan", L"平移"},
    {L"print ≈ ", L"打印 ≈ "},
    {L"reset view", L"重置视图"},
    {L"right", L"右"},
    {L"rotate", L"旋转"},
    {L"settings (top right, mouse)", L"设置（右上角，鼠标）"},
    {L"this help", L"本帮助"},
    {L"top", L"顶"},
    {L"top / bottom", L"顶 / 底"},
    {L"wireframe", L"线框"},
    {L"zoom in / out", L"放大 / 缩小"},
};

const std::unordered_map<std::wstring_view, const wchar_t*>& ZhHansTable() {
    static const std::unordered_map<std::wstring_view, const wchar_t*> table = [] {
        std::unordered_map<std::wstring_view, const wchar_t*> map;
        map.reserve(static_cast<size_t>(sizeof(kZhHans) / sizeof(kZhHans[0])) * 2);
        for (const ZhEntry& entry : kZhHans) map.emplace(entry.en, entry.zh);
        return map;
    }();
    return table;
}

constexpr wchar_t kLanguageSettingsKey[] = L"Software\\AppDataLow\\Software\\STLPreview\\Settings";

bool ReadEnvironmentLanguage(UiLanguage& language) {
    wchar_t value[32] = {};
    const DWORD length = GetEnvironmentVariableW(L"STLPREVIEW_LANG", value, ARRAYSIZE(value));
    if (length > 0 && length < ARRAYSIZE(value)) {
        if (_wcsicmp(value, L"tr") == 0) {
            language = UiLanguage::Turkish;
            return true;
        }
        if (_wcsicmp(value, L"en") == 0) {
            language = UiLanguage::English;
            return true;
        }
        if (_wcsicmp(value, L"zh") == 0 || _wcsicmp(value, L"zh-cn") == 0 ||
            _wcsicmp(value, L"zh-hans") == 0 || _wcsicmp(value, L"zh-sg") == 0) {
            language = UiLanguage::SimplifiedChinese;
            return true;
        }
    }
    return false;
}

UiLanguage DetectWindowsLanguage() {
    const WORD language = GetUserDefaultUILanguage();
    if (PRIMARYLANGID(language) == LANG_TURKISH) return UiLanguage::Turkish;
    if (PRIMARYLANGID(language) == LANG_CHINESE) {
        const WORD sub = SUBLANGID(language);
        if (sub == SUBLANG_CHINESE_SIMPLIFIED || sub == SUBLANG_CHINESE_SINGAPORE)
            return UiLanguage::SimplifiedChinese;
    }
    return UiLanguage::English;
}

int ReadLanguagePreference() {
    DWORD data = 0;
    DWORD size = sizeof(data);
    const LSTATUS status = RegGetValueW(HKEY_CURRENT_USER, kLanguageSettingsKey, kSettingUiLanguage,
                                        RRF_RT_REG_DWORD, nullptr, &data, &size);
    if (status != ERROR_SUCCESS || size != sizeof(data) || data > 3) return 0;
    return static_cast<int>(data);
}

bool WriteLanguagePreference(int value) {
    HKEY key = nullptr;
    if (RegCreateKeyExW(HKEY_CURRENT_USER, kLanguageSettingsKey, 0, nullptr, REG_OPTION_NON_VOLATILE, KEY_SET_VALUE,
                        nullptr, &key, nullptr) != ERROR_SUCCESS ||
        !key)
        return false;
    const DWORD data = static_cast<DWORD>(value);
    const bool ok = RegSetValueExW(key, kSettingUiLanguage, 0, REG_DWORD, reinterpret_cast<const BYTE*>(&data),
                                   sizeof(data)) == ERROR_SUCCESS;
    RegCloseKey(key);
    return ok;
}

UiLanguage ResolveLanguage(int preference) {
    switch (static_cast<UiLanguagePreference>(preference)) {
        case UiLanguagePreference::English: return UiLanguage::English;
        case UiLanguagePreference::Turkish: return UiLanguage::Turkish;
        case UiLanguagePreference::SimplifiedChinese: return UiLanguage::SimplifiedChinese;
        case UiLanguagePreference::System: break;
    }
    return DetectWindowsLanguage();
}

struct LanguageState {
    std::atomic<int> language{static_cast<int>(UiLanguage::English)};
    std::atomic<int> preference{0};
    std::atomic<uint64_t> generation{1};
    bool environmentOverride = false;
};

LanguageState& Language() {
    static LanguageState* state = [] {
        auto* result = new LanguageState();   // leaked on purpose (still needed during static destruction)
        UiLanguage environment = UiLanguage::English;
        result->environmentOverride = ReadEnvironmentLanguage(environment);
        result->preference.store(ReadLanguagePreference());
        result->language.store(result->environmentOverride
                                   ? static_cast<int>(environment)
                                   : static_cast<int>(ResolveLanguage(result->preference.load())));
        return result;
    }();
    return *state;
}

void ApplyLanguagePreference(int preference) {
    LanguageState& state = Language();
    if (state.environmentOverride) return;
    const UiLanguage next = ResolveLanguage(preference);
    if (next == static_cast<UiLanguage>(state.language.load())) return;
    state.language.store(static_cast<int>(next));
    state.generation.fetch_add(1, std::memory_order_relaxed);
}

}  // namespace

UiLanguage CurrentUiLanguage() {
    return static_cast<UiLanguage>(Language().language.load(std::memory_order_relaxed));
}

int UiLanguagePreferenceValue() {
    return Language().preference.load(std::memory_order_relaxed);
}

void SyncUiLanguagePreference() {
    LanguageState& state = Language();
    const int preference = ReadLanguagePreference();
    if (preference == state.preference.load(std::memory_order_relaxed)) return;
    state.preference.store(preference, std::memory_order_relaxed);
    ApplyLanguagePreference(preference);
}

bool SetUiLanguagePreference(UiLanguagePreference preference) {
    const int value = static_cast<int>(preference);
    if (value < 0 || value > 3) return false;
    if (!WriteLanguagePreference(value)) return false;
    LanguageState& state = Language();
    state.preference.store(value, std::memory_order_relaxed);
    ApplyLanguagePreference(value);
    return true;
}

uint64_t UiLanguageGeneration() {
    return Language().generation.load(std::memory_order_relaxed);
}

const wchar_t* UiLocaleName() {
    switch (CurrentUiLanguage()) {
        case UiLanguage::Turkish: return L"tr-TR";
        case UiLanguage::SimplifiedChinese: return L"zh-CN";
        case UiLanguage::English: break;
    }
    return L"en-US";
}

const wchar_t* L10n(const wchar_t* tr, const wchar_t* en) {
    switch (CurrentUiLanguage()) {
        case UiLanguage::Turkish: return tr;
        case UiLanguage::SimplifiedChinese: {
            if (!en) return L"";
            const auto& table = ZhHansTable();
            const auto found = table.find(std::wstring_view(en));
            return found != table.end() ? found->second : en;
        }
        case UiLanguage::English: break;
    }
    return en ? en : L"";
}
