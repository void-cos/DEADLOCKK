#pragma once
#include "Theme.hpp"
#include <imgui.h>

namespace deadlock {
namespace gui {

class UI {
public:
    
    static bool SquareButton(const char* label, const ImVec2& size = ImVec2(0, 0));
    
    
    static void WindowHeader(const char* title, const char* icon = "");
};

} 
} 