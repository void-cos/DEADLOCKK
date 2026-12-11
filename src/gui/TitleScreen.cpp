#include "deadlock/gui/TitleScreen.hpp"
#include "deadlock/gui/Application.hpp"
#include "deadlock/gui/Theme.hpp"
#include "deadlock/gui/UI.hpp"
#include <imgui.h>

namespace deadlock {
namespace gui {

void TitleScreen::render(Application& app) {
    ImGuiIO& io = ImGui::GetIO();
    
    // --- SUBTLE BACKGROUND DECORATIONS ---
    ImDrawList* draw_list = ImGui::GetBackgroundDrawList();
    ImU32 faintText = IM_COL32(15, 40, 15, 255);
    
    // Scattered terminal fragments
    draw_list->AddText(ImVec2(50, 100), faintText, "INIT_SYS_BOOT_");
    draw_list->AddText(ImVec2(io.DisplaySize.x - 200, 50), faintText, "MEM: 0x00A4F");
    draw_list->AddText(ImVec2(io.DisplaySize.x - 150, io.DisplaySize.y - 100), faintText, "ERR_CODE: 0x00");
    draw_list->AddText(ImVec2(100, io.DisplaySize.y - 150), faintText, "SECTOR: DEADLOCK");
    draw_list->AddLine(ImVec2(80, 120), ImVec2(250, 120), faintText);
    
    // Very faint technical lines
    draw_list->AddRect(ImVec2(io.DisplaySize.x - 250, 100), ImVec2(io.DisplaySize.x - 100, 150), faintText);
    draw_list->AddLine(ImVec2(io.DisplaySize.x - 250, 125), ImVec2(io.DisplaySize.x - 100, 125), faintText);

    // --- MAIN UI ---
    ImGui::SetNextWindowPos(ImVec2(0, 0));
    ImGui::SetNextWindowSize(io.DisplaySize);
    
    ImGuiWindowFlags flags = ImGuiWindowFlags_NoDecoration | 
                             ImGuiWindowFlags_NoMove | 
                             ImGuiWindowFlags_NoResize | 
                             ImGuiWindowFlags_NoSavedSettings |
                             ImGuiWindowFlags_NoBringToFrontOnFocus;

    ImGui::PushStyleColor(ImGuiCol_WindowBg, IM_COL32(0,0,0,0)); // Transparent to show background
    ImGui::Begin("TitleScreen", nullptr, flags);
    ImGui::PopStyleColor();

    float windowWidth = ImGui::GetWindowWidth();
    float windowHeight = ImGui::GetWindowHeight();
    
    const char* title = "DEADLOCK";
    ImGui::SetWindowFontScale(3.5f); 
    ImVec2 titleSize = ImGui::CalcTextSize(title);
    
    float startY = windowHeight * 0.15f; 
    float centerX = (windowWidth - titleSize.x) * 0.5f;

    ImGui::SetCursorPos(ImVec2(centerX, startY));
    ImGui::TextColored(Theme::ColorTextBright, "%s", title);
    
    ImGui::SetWindowFontScale(1.2f); 
    
    float menuStartY = startY + titleSize.y + 60.0f; 
    float buttonWidth = 350.0f; 
    float buttonHeight = 35.0f;
    float buttonX = (windowWidth - buttonWidth) * 0.5f;

    ImGui::SetCursorPos(ImVec2(buttonX, menuStartY));
    
    ImGui::BeginGroup();
    
    if (UI::SquareButton("NEW SIMULATION", ImVec2(buttonWidth, buttonHeight))) {
        app.startNewSimulation();
    }
    ImGui::Dummy(ImVec2(0, 8)); 
    
    if (UI::SquareButton("CONTINUE PROJECT", ImVec2(buttonWidth, buttonHeight))) {
        showContinueWarning_ = true;
    }
    ImGui::Dummy(ImVec2(0, 8));
    
    if (UI::SquareButton("SAMPLE NETWORKS", ImVec2(buttonWidth, buttonHeight))) {
        app.startNewSimulation();
    }
    ImGui::Dummy(ImVec2(0, 8));
    
    if (UI::SquareButton("SETTINGS", ImVec2(buttonWidth, buttonHeight))) {
        showSettings_ = true;
    }
    ImGui::Dummy(ImVec2(0, 8));
    
    if (UI::SquareButton("EXIT", ImVec2(buttonWidth, buttonHeight))) {
        app.stop();
    }

    ImGui::EndGroup();
    ImGui::SetWindowFontScale(1.0f);

    // (Keep your existing modals here for NO SAVE FOUND and SETTINGS)
    // ... [Keep the original modal code from Stage 3] ...
    
    // Simplified modal restoration for brevity
    if (showContinueWarning_) ImGui::OpenPopup("NO SAVE FOUND");
    if (ImGui::BeginPopupModal("NO SAVE FOUND", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
        ImGui::TextColored(Theme::ColorDanger, "No saved projects detected on this system.");
        if (UI::SquareButton("CLOSE", ImVec2(100, 30))) { showContinueWarning_ = false; ImGui::CloseCurrentPopup(); }
        ImGui::EndPopup();
    }

    ImGui::End();
}

} // namespace gui
} // namespace deadlock