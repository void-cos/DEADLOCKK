#include "deadlock/gui/windows/RiskWindow.hpp"
#include "deadlock/gui/Theme.hpp"
#include "deadlock/RiskAssessor.hpp"
#include <imgui.h>

namespace deadlock { namespace gui {
void RiskWindow::render(Application& app) {
    const Network& net = app.getActiveNetwork();
    auto topRisks = RiskAssessor::getTopRisks(net, 5);

    ImGui::Text("GLOBAL RISK ANALYSIS");
    ImGui::Separator();
    
    float totalRisk = 0;
    for (const auto& r : topRisks) totalRisk += r.normalizedRisk;
    
    ImGui::Text("System Threat Level:");
    ImGui::SameLine();
    if (totalRisk > 200) ImGui::TextColored(Theme::ColorDanger, "CRITICAL");
    else if (totalRisk > 100) ImGui::TextColored(ImVec4(1,1,0,1), "ELEVATED");
    else ImGui::TextColored(Theme::ColorSuccess, "NOMINAL");

    ImGui::Dummy(ImVec2(0, 10));
    ImGui::Text("TOP ACTIVE VULNERABILITIES:");
    if (ImGui::BeginTable("vuln_table", 3, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg)) {
        ImGui::TableSetupColumn("Asset");
        ImGui::TableSetupColumn("Vulnerability");
        ImGui::TableSetupColumn("Risk Score");
        ImGui::TableHeadersRow();
        for (const auto& risk : topRisks) {
            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(0); ImGui::Text("%s", risk.assetId.c_str());
            ImGui::TableSetColumnIndex(1); ImGui::Text("%s", risk.vulnId.c_str());
            ImGui::TableSetColumnIndex(2); ImGui::TextColored(Theme::ColorDanger, "%.1f", risk.normalizedRisk);
        }
        ImGui::EndTable();
    }
}
}}