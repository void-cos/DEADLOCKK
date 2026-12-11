#include "deadlock/gui/windows/AttackPathsWindow.hpp"
#include "deadlock/gui/Theme.hpp"
#include "deadlock/AttackAnalyzer.hpp"
#include <imgui.h>

namespace deadlock { namespace gui {
void AttackPathsWindow::render(Application& app) {
    const Network& net = app.getActiveNetwork();
    
    auto bfs = AttackAnalyzer::findFewestConnections(net, "internet", "crown");
    auto dij = AttackAnalyzer::findLowestCost(net, "internet", "crown");

    ImGui::Text("TARGET: CROWN JEWEL");
    ImGui::Separator();
    
    ImGui::TextColored(Theme::ColorTextBright, "BFS (Shortest Path):");
    if (bfs.reachable) {
        for (size_t i = 0; i < bfs.assetIds.size(); ++i) {
            ImGui::SameLine(); ImGui::Text("%s", bfs.assetIds[i].c_str());
            if (i < bfs.assetIds.size() - 1) { ImGui::SameLine(); ImGui::Text("->"); }
        }
    } else ImGui::TextColored(Theme::ColorSuccess, "No route found. Target secured.");

    ImGui::Dummy(ImVec2(0, 10));
    ImGui::TextColored(Theme::ColorTextBright, "Dijkstra (Lowest Risk):");
    if (dij.reachable) {
        for (size_t i = 0; i < dij.assetIds.size(); ++i) {
            ImGui::SameLine(); ImGui::Text("%s", dij.assetIds[i].c_str());
            if (i < dij.assetIds.size() - 1) { ImGui::SameLine(); ImGui::Text("->"); }
        }
    } else ImGui::TextColored(Theme::ColorSuccess, "No route found. Target secured.");
}
}}