#include "deadlock/gui/windows/PatchCenterWindow.hpp"
#include "deadlock/gui/Theme.hpp"
#include "deadlock/gui/UI.hpp"
#include <imgui.h>

namespace deadlock { namespace gui {
void PatchCenterWindow::render(Application& app) {
    DefenseSimulator* sim = app.getSimulator();
    if (!sim) return;

    const Network& net = sim->getCurrentNetwork();

    ImGui::Text("VULNERABILITY PATCHING");
    ImGui::Separator();
    
    for (const auto& asset : net.getAssets()) {
        for (const auto& vuln : asset->getVulnerabilities()) {
            if (!vuln.isPatched()) {
                ImGui::Text("%s: %s (Risk: %.1f)", asset->getId().c_str(), vuln.getId().c_str(), vuln.riskScore());
                ImGui::SameLine();
                if (UI::SquareButton(("PATCH##" + vuln.getId()).c_str(), ImVec2(80, 20))) {
                    if (sim->applyPatch(asset->getId(), vuln.getId())) {
                        ImGui::OpenPopup("PATCH SUCCESS");
                    }
                }
            }
        }
    }

    if (ImGui::BeginPopupModal("PATCH SUCCESS", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
        ImGui::TextColored(Theme::ColorSuccess, "Vulnerability successfully patched.");
        ImGui::Text("Network risk and attack paths have been recalculated.");
        ImGui::Dummy(ImVec2(0, 10));
        if (UI::SquareButton("OK", ImVec2(100, 30))) {
            ImGui::CloseCurrentPopup();
        }
        ImGui::EndPopup();
    }
}
}}