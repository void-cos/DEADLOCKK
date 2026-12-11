#include "deadlock/gui/windows/WhatIfWindow.hpp"
#include "deadlock/gui/Theme.hpp"
#include "deadlock/gui/UI.hpp"
#include <imgui.h>

namespace deadlock { namespace gui {
void WhatIfWindow::render(Application& app) {
    DefenseSimulator* sim = app.getSimulator();
    if (!sim) return;

    auto curr = sim->getCurrentMetrics("internet", "crown");
    auto base = sim->getBaselineMetrics("internet", "crown");

    ImGui::Text("WHAT-IF SIMULATOR");
    ImGui::Separator();
    
    ImGui::Text("Baseline Risk Cost: %.1f", base.pathRiskCost);
    ImGui::Text("Current Risk Cost:  %.1f", curr.pathRiskCost);
    
    ImGui::Dummy(ImVec2(0, 10));
    if (UI::SquareButton("UNDO LAST ACTION", ImVec2(150, 30))) {
        sim->undo();
    }
}
}}