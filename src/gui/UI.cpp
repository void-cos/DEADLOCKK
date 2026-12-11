#include "deadlock/gui/UI.hpp"

namespace deadlock {
namespace gui {

bool UI::SquareButton(const char* label, const ImVec2& size) {
    
    ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 1.0f);
    
    
    ImGui::PushStyleColor(ImGuiCol_Button, Theme::ColorFrameBg);
    ImGui::PushStyleColor(ImGuiCol_Text, Theme::ColorTextBright);
    ImGui::PushStyleColor(ImGuiCol_Border, Theme::ColorBorder);
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, Theme::ColorBorder);
    
    bool pressed = ImGui::Button(label, size);
    
    ImGui::PopStyleColor(4);
    ImGui::PopStyleVar(2);
    
    return pressed;
}

void UI::WindowHeader(const char* title, const char* icon) {
    
    ImDrawList* draw_list = ImGui::GetWindowDrawList();
    ImVec2 p = ImGui::GetCursorScreenPos();
    float width = ImGui::GetWindowWidth();
    float height = ImGui::GetTextLineHeight() + 8.0f;

    
    draw_list->AddRectFilled(p, ImVec2(p.x + width, p.y + height), ImGui::GetColorU32(Theme::ColorFrameBg));
    

    ImGui::SetCursorPosX(ImGui::GetCursorPosX() + 4.0f);
    ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 4.0f);
    ImGui::TextColored(Theme::ColorTextBright, "%s %s", icon, title);
    
    
    ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 8.0f);
    ImGui::Separator();
}

} 
} 