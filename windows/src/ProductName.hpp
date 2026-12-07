#pragma once
#include <array>
#include <string>

// The former registry and cursor paths are read only for upgrades.
inline std::array<std::wstring, 2> previousProductNames() {
    return {std::wstring(L"Sweet") + L"Cat", std::wstring(L"Kuro") + L"Cat"};
}
