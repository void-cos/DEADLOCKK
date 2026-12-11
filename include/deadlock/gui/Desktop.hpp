#pragma once
#include <string>
#include <vector>
#include <imgui.h>
#include "deadlock/gui/windows/NetworkWindow.hpp"
#include "deadlock/gui/windows/RiskWindow.hpp"
#include "deadlock/gui/windows/AttackerLabWindow.hpp"
#include "deadlock/gui/windows/VulnWindow.hpp"
#include "deadlock/gui/windows/AttackPathsWindow.hpp"
#include "deadlock/gui/windows/PatchCenterWindow.hpp"
#include "deadlock/gui/windows/WhatIfWindow.hpp"
#include "deadlock/gui/windows/SimpleWindows.hpp"

namespace deadlock {
namespace gui {

class Application;

enum class AppType {
    Network, Vulnerabilities, AttackPaths, RiskAnalysis,
    AttackerLab, PatchCenter, WhatIfSimulator, SimulationReplay, Reports, Projects
};

struct AppWindow {
    AppType type;
    std::string title;
    std::string shortTitle;
    bool isOpen;
    bool isMinimized;
    ImVec2 pos;
    ImVec2 size;
    ImVec2 iconPos;
    float alpha = 0.0f;       // Animation state
    bool isClosing = false;   // Animation trigger
};

class Desktop {
public:
    Desktop();
    // Added float dt for animations
    void render(Application& app, float dt, float meltdownTime = -1.0f, int meltdownStage = 0);
    void openWindow(AppType type);

private:
    void renderBackground();
    void renderIcons(Application& app, float meltdownTime, int meltdownStage);
    void renderTaskbar(Application& app);
    void renderWindows(Application& app, float dt, float meltdownTime, int meltdownStage);

    void drawIcon(ImDrawList* draw_list, ImVec2 center, AppType type, ImU32 color);

    std::vector<AppWindow> windows_;

    NetworkWindow networkWindow_;
    RiskWindow riskWindow_;
    AttackerLabWindow labWindow_;
    VulnWindow vulnWindow_;
    AttackPathsWindow pathsWindow_;
    PatchCenterWindow patchWindow_;
    WhatIfWindow whatIfWindow_;
    ReportsWindow reportsWindow_;
    ReplayWindow replayWindow_;
    ProjectsWindow projectsWindow_;
};

} // namespace gui
} // namespace deadlock