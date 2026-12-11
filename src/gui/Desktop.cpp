#include "deadlock/gui/Desktop.hpp"
#include "deadlock/gui/Application.hpp"
#include "deadlock/gui/Theme.hpp"
#include "deadlock/gui/UI.hpp"
#include <string>
#include <cmath>
#include <algorithm>
#include <cstdlib> // For rand()

using namespace std;

namespace deadlock {
namespace gui {

Desktop::Desktop() {
    windows_.push_back({ AppType::Network, "Network", "NET", false, false, ImVec2(150, 50), ImVec2(450, 350), ImVec2(40, 50), 0.0f, false });
    windows_.push_back({ AppType::Vulnerabilities, "Vulnerabilities", "VULN", false, false, ImVec2(200, 80), ImVec2(400, 350), ImVec2(120, 120), 0.0f, false });
    windows_.push_back({ AppType::AttackPaths, "Attack Paths", "PATHS", false, false, ImVec2(250, 110), ImVec2(450, 300), ImVec2(50, 200), 0.0f, false });
    windows_.push_back({ AppType::RiskAnalysis, "Risk Analysis", "RISK", false, false, ImVec2(300, 140), ImVec2(400, 350), ImVec2(140, 270), 0.0f, false });
    windows_.push_back({ AppType::AttackerLab, "Attacker Lab", "LAB", false, false, ImVec2(350, 170), ImVec2(400, 300), ImVec2(45, 350), 0.0f, false });
    windows_.push_back({ AppType::PatchCenter, "Patch Center", "PATCH", false, false, ImVec2(400, 200), ImVec2(400, 300), ImVec2(130, 420), 0.0f, false });
    windows_.push_back({ AppType::WhatIfSimulator, "What-if Sim", "WHAT-IF", false, false, ImVec2(450, 230), ImVec2(400, 300), ImVec2(55, 500), 0.0f, false });
    windows_.push_back({ AppType::SimulationReplay, "Sim Replay", "REPLAY", false, false, ImVec2(500, 260), ImVec2(400, 300), ImVec2(150, 580), 0.0f, false });
    windows_.push_back({ AppType::Reports, "Reports", "REPORTS", false, false, ImVec2(550, 290), ImVec2(400, 350), ImVec2(260, 80), 0.0f, false });
    windows_.push_back({ AppType::Projects, "Projects", "FILES", false, false, ImVec2(600, 320), ImVec2(400, 300), ImVec2(280, 220), 0.0f, false });
}

void Desktop::render(Application& app, float dt, float meltdownTime, int meltdownStage) {
    renderBackground();
    renderIcons(app, meltdownTime, meltdownStage);
    renderWindows(app, dt, meltdownTime, meltdownStage);
    renderTaskbar(app);
}

void Desktop::openWindow(AppType type) {
    for (auto& win : windows_) {
        if (win.type == type) {
            win.isOpen = true;
            win.isMinimized = false;
            win.isClosing = false;
            win.alpha = 0.0f;
            string windowName = win.title + "###" + to_string((int)win.type);
            ImGui::SetWindowFocus(windowName.c_str());
            break;
        }
    }
}

void Desktop::renderBackground() {
    ImDrawList* draw_list = ImGui::GetBackgroundDrawList();
    ImGuiIO& io = ImGui::GetIO();
    ImU32 faintText = IM_COL32(15, 40, 15, 255); 
    draw_list->AddText(ImVec2(io.DisplaySize.x - 400, 100), faintText, "SYS.STATUS: MONITORING");
    draw_list->AddText(ImVec2(io.DisplaySize.x - 350, 120), faintText, "MEM.ALLOC: 0x7F4A2B");
}

void Desktop::drawIcon(ImDrawList* draw_list, ImVec2 center, AppType type, ImU32 color) {
    ImU32 thickColor = color;
    switch (type) {
        case AppType::Network:
            draw_list->AddCircleFilled(ImVec2(center.x - 10, center.y), 4, thickColor);
            draw_list->AddCircleFilled(ImVec2(center.x + 10, center.y - 10), 4, thickColor);
            draw_list->AddCircleFilled(ImVec2(center.x + 10, center.y + 10), 4, thickColor);
            draw_list->AddLine(ImVec2(center.x - 6, center.y), ImVec2(center.x + 6, center.y - 6), thickColor, 2.0f);
            draw_list->AddLine(ImVec2(center.x - 6, center.y), ImVec2(center.x + 6, center.y + 6), thickColor, 2.0f);
            break;
        case AppType::Vulnerabilities:
            draw_list->AddTriangle(ImVec2(center.x, center.y - 12), ImVec2(center.x - 12, center.y + 10), ImVec2(center.x + 12, center.y + 10), thickColor, 2.0f);
            draw_list->AddLine(ImVec2(center.x, center.y - 2), ImVec2(center.x, center.y + 4), thickColor, 3.0f);
            break;
        case AppType::AttackPaths:
            draw_list->AddLine(ImVec2(center.x - 12, center.y), ImVec2(center.x + 4, center.y), thickColor, 2.0f);
            draw_list->AddLine(ImVec2(center.x + 4, center.y), ImVec2(center.x + 12, center.y - 8), thickColor, 2.0f);
            draw_list->AddLine(ImVec2(center.x + 4, center.y), ImVec2(center.x + 12, center.y + 8), thickColor, 2.0f);
            break;
        case AppType::RiskAnalysis:
            draw_list->AddRect(ImVec2(center.x - 12, center.y - 12), ImVec2(center.x + 12, center.y + 12), thickColor, 0.0f, 0, 2.0f);
            break;
        case AppType::AttackerLab:
            draw_list->AddText(ImVec2(center.x - 8, center.y - 8), thickColor, ">_");
            break;
        case AppType::PatchCenter:
            draw_list->AddLine(ImVec2(center.x - 8, center.y - 8), ImVec2(center.x + 8, center.y + 8), thickColor, 4.0f);
            draw_list->AddLine(ImVec2(center.x - 8, center.y + 8), ImVec2(center.x + 8, center.y - 8), thickColor, 4.0f);
            break;
        default:
            draw_list->AddRect(ImVec2(center.x - 10, center.y - 10), ImVec2(center.x + 10, center.y + 10), thickColor, 0.0f, 0, 2.0f);
            break;
    }
}

void Desktop::renderIcons(Application& app, float meltdownTime, int meltdownStage) {
    ImGuiIO& io = ImGui::GetIO();
    float taskbarHeight = 40.0f;
    
    ImGui::SetNextWindowPos(ImVec2(0, 0));
    ImGui::SetNextWindowSize(ImVec2(io.DisplaySize.x, io.DisplaySize.y - taskbarHeight));
    ImGuiWindowFlags flags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoBackground | 
                             ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings;
    
    ImGui::Begin("DesktopArea", nullptr, flags);
    ImDrawList* draw_list = ImGui::GetWindowDrawList();

    for (auto& win : windows_) {
        ImVec2 drawPos = win.iconPos;
        if (meltdownStage >= 1 && meltdownStage <= 4) {
            float intensity = (meltdownStage == 4) ? 6.0f : 2.0f;
            drawPos.x += sin(meltdownTime * 120.0f) * intensity;
            drawPos.y += cos(meltdownTime * 145.0f) * intensity;
        }

        ImGui::SetCursorScreenPos(drawPos);
        ImGui::InvisibleButton(win.title.c_str(), ImVec2(80, 80));
        
        bool hovered = ImGui::IsItemHovered();
        if (ImGui::IsItemClicked() && meltdownStage == 0) {
            win.isOpen = true;
            win.isMinimized = false;
            win.isClosing = false;
            win.alpha = 0.0f;
            ImGui::SetWindowFocus((win.title + "###" + to_string((int)win.type)).c_str());
            app.onAppOpened(); 
        }

        if (hovered && meltdownStage == 0) {
            draw_list->AddRect(drawPos, ImVec2(drawPos.x + 80, drawPos.y + 80), ImGui::GetColorU32(Theme::ColorBorder), 0.0f, 0, 1.0f);
        }

        ImU32 iconColor = hovered ? ImGui::GetColorU32(Theme::ColorSuccess) : ImGui::GetColorU32(Theme::ColorText);
        drawIcon(draw_list, ImVec2(drawPos.x + 40, drawPos.y + 30), win.type, iconColor);

        ImVec2 textSize = ImGui::CalcTextSize(win.shortTitle.c_str());
        draw_list->AddText(ImVec2(drawPos.x + (80.0f - textSize.x) * 0.5f, drawPos.y + 55), 
                           hovered ? ImGui::GetColorU32(Theme::ColorTextBright) : ImGui::GetColorU32(Theme::ColorText), 
                           win.shortTitle.c_str());
        if (hovered) ImGui::SetTooltip("%s", win.title.c_str());
    }
    ImGui::End();
}

void Desktop::renderWindows(Application& app, float dt, float meltdownTime, int meltdownStage) {
    for (auto& win : windows_) {
        
        // --- MELTDOWN CHAOS: Aggressive random opening ---
        if (meltdownStage == 2 || meltdownStage == 4) {
            if (rand() % 10 == 0) { // 10% chance per frame per window
                if (win.isOpen && !win.isClosing) {
                    win.isClosing = true; // Trigger fade-out
                } else if (!win.isOpen && !win.isClosing) {
                    win.isOpen = true;
                    win.isClosing = false;
                    win.alpha = 0.0f;
                    // Randomize position to make it truly chaotic
                    win.pos = ImVec2((float)(rand() % 800 + 100), (float)(rand() % 400 + 100));
                }
                win.isMinimized = false;
            }
        }

        if (!win.isOpen && !win.isClosing) continue;

        // --- WINDOW ANIMATION LOGIC ---
        if (win.isClosing) {
            win.alpha -= dt * 8.0f;
            if (win.alpha <= 0.0f) {
                win.alpha = 0.0f;
                win.isOpen = false;
                win.isClosing = false;
                continue; 
            }
        } else {
            win.alpha += dt * 8.0f;
            if (win.alpha > 1.0f) win.alpha = 1.0f;
        }

        if (win.isMinimized) continue;

        string windowName = win.title + "###" + to_string((int)win.type);
        ImVec2 drawPos = win.pos;
        
        // Vibrate windows during meltdown
        if (meltdownStage >= 1 && meltdownStage <= 4) {
            float intensity = (meltdownStage == 4) ? 10.0f : 3.0f;
            drawPos.x += sin(meltdownTime * 130.0f) * intensity;
            drawPos.y += cos(meltdownTime * 160.0f) * intensity;
        }

        ImGui::SetNextWindowSize(win.size, ImGuiCond_FirstUseEver);
        ImGui::SetNextWindowPos(drawPos, meltdownStage > 0 ? ImGuiCond_Always : ImGuiCond_FirstUseEver);
        
        ImGui::SetNextWindowBgAlpha(win.alpha);
        ImGui::PushStyleVar(ImGuiStyleVar_Alpha, win.alpha);

        bool open = true;
        ImGuiWindowFlags flags = ImGuiWindowFlags_NoCollapse;
        if (meltdownStage > 0) flags |= ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoBringToFrontOnFocus;

        if (ImGui::Begin(windowName.c_str(), &open, flags)) {
            UI::WindowHeader(win.title.c_str(), "");
            ImGui::Dummy(ImVec2(0, 5));

            switch (win.type) {
                case AppType::Network:         networkWindow_.render(app); break;
                case AppType::RiskAnalysis:    riskWindow_.render(app); break;
                case AppType::AttackerLab:     labWindow_.render(app); break;
                case AppType::Vulnerabilities: vulnWindow_.render(app); break;
                case AppType::AttackPaths:     pathsWindow_.render(app); break;
                case AppType::PatchCenter:     patchWindow_.render(app); break;
                case AppType::WhatIfSimulator: whatIfWindow_.render(app); break;
                case AppType::SimulationReplay: replayWindow_.render(app); break;
                case AppType::Reports:         reportsWindow_.render(app); break;
                case AppType::Projects:        projectsWindow_.render(app); break;
            }
            win.size = ImGui::GetWindowSize(); 
        }
        ImGui::End();
        ImGui::PopStyleVar();

        if (!open && !win.isClosing && meltdownStage == 0) {
            win.isClosing = true; 
        }
    }
}

void Desktop::renderTaskbar(Application& app) {
    ImGuiIO& io = ImGui::GetIO();
    ImGui::SetNextWindowPos(ImVec2(0, io.DisplaySize.y - 40));
    ImGui::SetNextWindowSize(ImVec2(io.DisplaySize.x, 40));

    ImGuiWindowFlags flags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | 
                             ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoSavedSettings | 
                             ImGuiWindowFlags_NoBringToFrontOnFocus;
    
    ImGui::PushStyleColor(ImGuiCol_WindowBg, Theme::ColorFrameBg);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(5, 5));
    ImGui::Begin("Taskbar", nullptr, flags);
    
    static float blinkTimer = 0.0f;
    blinkTimer += io.DeltaTime;
    ImGui::TextColored(Theme::ColorSuccess, "SYS >%s", fmod(blinkTimer, 1.0f) < 0.5f ? "_" : " ");
    ImGui::SameLine();
    
    for (auto& win : windows_) {
        if (win.isOpen && !win.isClosing) {
            if (UI::SquareButton(win.shortTitle.c_str(), ImVec2(0, 30))) {
                string windowName = win.title + "###" + to_string((int)win.type);
                if (win.isMinimized) {
                    win.isMinimized = false;
                    ImGui::SetWindowFocus(windowName.c_str());
                    app.onAppOpened(); 
                } else {
                    win.isMinimized = true; 
                }
            }
            ImGui::SameLine();
        }
    }
    ImGui::End();
    ImGui::PopStyleVar();
    ImGui::PopStyleColor();
}

} // namespace gui
} // namespace deadlock