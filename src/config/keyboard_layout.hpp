#pragma once

#include <windows.h>

#include <cwchar>

namespace tsf::config {

enum class KeyboardLayout {
    standard,
    eten,
};

inline constexpr wchar_t settings_registry_key[] = L"Software\\Llavon\\IME";
inline constexpr wchar_t keyboard_layout_registry_value[] = L"KeyboardLayout";

inline KeyboardLayout read_keyboard_layout() noexcept {
    wchar_t value[32] = {};
    DWORD size = sizeof(value);
    const LONG result = RegGetValueW(HKEY_CURRENT_USER, settings_registry_key,
                                     keyboard_layout_registry_value, RRF_RT_REG_SZ, nullptr, value,
                                     &size);
    if (result == ERROR_SUCCESS && _wcsicmp(value, L"eten") == 0) {
        return KeyboardLayout::eten;
    }
    return KeyboardLayout::standard;
}

}  // namespace tsf::config
