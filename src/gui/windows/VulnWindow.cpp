#include "deadlock/gui/windows/VulnWindow.hpp"
#include "deadlock/gui/Theme.hpp"
#include <imgui.h>

namespace deadlock { namespace gui {
void VulnWindow::render(Application& app) {
    const Network& net = app.getActiveNetwork();
    ImGui::Text("VULNERABILITY STATUS");
    ImGui::Separator();
    
    if (ImGui::BeginTable("vulns", 4, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg)) {
        ImGui::TableSetupColumn("Asset");
        ImGui::TableSetupColumn("Vulnerability");
        ImGui::TableSetupColumn("Severity");
        ImGui::TableSetupColumn("Status");
        ImGui::TableHeadersRow();
        for (const auto& asset : net.getAssets()) {
            for (const auto& vuln : asset->getVulnerabilities()) {
                ImGui::TableNextRow();
                ImGui::TableSetColumnIndex(0); ImGui::Text("%s", asset->getId().c_str());
                ImGui::TableSetColumnIndex(1); ImGui::Text("%s", vuln.getId().c_str());
                ImGui::TableSetColumnIndex(2); ImGui::Text("%.1f", vuln.getSeverity());
                ImGui::TableSetColumnIndex(3); 
                if (vuln.isPatched()) ImGui::TextColored(Theme::ColorSuccess, "PATCHED");
                else ImGui::TextColored(Theme::ColorDanger, "ACTIVE");
            }
        }
        ImGui::EndTable();
    }
}
}}