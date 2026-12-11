#include "deadlock/gui/Theme.hpp"
#include <iostream>
#include <fstream> 

namespace deadlock {
namespace gui {


static bool checkFileExists(const std::string& path) {
    std::ifstream file(path);
    return file.good();
}

void Theme::Apply() {
    ImGuiStyle& style = ImGui::GetStyle();
    
    
    style.WindowRounding    = 0.0f;
    style.ChildRounding     = 0.0f;
    style.FrameRounding     = 0.0f;
    style.PopupRounding     = 0.0f;
    style.ScrollbarRounding = 0.0f;
    style.GrabRounding      = 0.0f;
    style.TabRounding       = 0.0f;

    
    style.WindowBorderSize  = 1.0f;
    style.FrameBorderSize   = 1.0f;
    style.PopupBorderSize   = 1.0f;
    
    
    style.WindowPadding     = ImVec2(8.0f, 8.0f);
    style.FramePadding      = ImVec2(6.0f, 4.0f);
    style.ItemSpacing       = ImVec2(8.0f, 6.0f);

    
    ImVec4* colors = style.Colors;
    colors[ImGuiCol_Text]                   = ColorText;
    colors[ImGuiCol_TextDisabled]           = ImVec4(0.4f, 0.5f, 0.4f, 1.0f);
    colors[ImGuiCol_WindowBg]               = ColorWindowBg;
    colors[ImGuiCol_ChildBg]                = ColorBackground;
    colors[ImGuiCol_PopupBg]                = ColorWindowBg;
    colors[ImGuiCol_Border]                 = ColorBorder;
    colors[ImGuiCol_BorderShadow]           = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);
    
    
    colors[ImGuiCol_FrameBg]                = ColorFrameBg;
    colors[ImGuiCol_FrameBgHovered]         = ImVec4(0.15f, 0.25f, 0.15f, 1.0f);
    colors[ImGuiCol_FrameBgActive]          = ImVec4(0.20f, 0.35f, 0.20f, 1.0f);
    
    
    colors[ImGuiCol_TitleBg]                = ColorBackground;
    colors[ImGuiCol_TitleBgActive]          = ColorFrameBg;
    colors[ImGuiCol_TitleBgCollapsed]       = ColorBackground;
    
    
    colors[ImGuiCol_Button]                 = ColorFrameBg;
    colors[ImGuiCol_ButtonHovered]          = ImVec4(0.15f, 0.30f, 0.15f, 1.0f);
    colors[ImGuiCol_ButtonActive]           = ColorSuccess;
    
    
    colors[ImGuiCol_Header]                 = ColorFrameBg;
    colors[ImGuiCol_HeaderHovered]          = ImVec4(0.15f, 0.30f, 0.15f, 1.0f);
    colors[ImGuiCol_HeaderActive]           = ColorBorder;
}

void Theme::LoadFonts() {
    ImGuiIO& io = ImGui::GetIO();
    const char* fontPath = "assets/fonts/pixel.ttf";
    
    
    if (checkFileExists(fontPath)) {
        io.Fonts->AddFontFromFileTTF(fontPath, 18.0f);
    } else {
        
        io.Fonts->AddFontDefault();
        io.FontGlobalScale = 1.5f;
        std::cout << "[Theme] Warning: Pixel font not found at " << fontPath 
                  << ". Using scaled default font." << std::endl;
    }
}

} 
} 