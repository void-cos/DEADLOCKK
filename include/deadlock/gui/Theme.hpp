#pragma once
#include <imgui.h>
#include <string>

namespace deadlock {
namespace gui {

class Theme {
public:
    static void Apply();
    static void LoadFonts();

    static constexpr ImVec4 ColorBackground   = ImVec4(0.02f, 0.04f, 0.02f, 1.00f);
    static constexpr ImVec4 ColorWindowBg     = ImVec4(0.05f, 0.10f, 0.05f, 1.00f);
    static constexpr ImVec4 ColorFrameBg      = ImVec4(0.08f, 0.15f, 0.08f, 1.00f);
    static constexpr ImVec4 ColorText         = ImVec4(0.78f, 0.90f, 0.78f, 1.00f);
    static constexpr ImVec4 ColorTextBright   = ImVec4(0.90f, 1.00f, 0.90f, 1.00f);
    static constexpr ImVec4 ColorTextDisabled = ImVec4(0.40f, 0.50f, 0.40f, 1.00f);
    static constexpr ImVec4 ColorSuccess      = ImVec4(0.00f, 1.00f, 0.00f, 1.00f);
    static constexpr ImVec4 ColorDanger       = ImVec4(1.00f, 0.20f, 0.20f, 1.00f);
    static constexpr ImVec4 ColorBorder       = ImVec4(0.20f, 0.40f, 0.20f, 1.00f);
};

} // namespace gui
} // namespace deadlock