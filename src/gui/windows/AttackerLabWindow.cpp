#include "deadlock/gui/windows/AttackerLabWindow.hpp"
#include "deadlock/gui/Theme.hpp"
#include "deadlock/gui/UI.hpp"
#include "deadlock/AttackStrategy.hpp"
#include <imgui.h>

namespace deadlock {
namespace gui {

void AttackerLabWindow::render(Application& app) {
    Network* net = app.getNetwork();
    if (!net) return;

    ImGui::Text("ATTACKER SIMULATION LAB");
    ImGui::Separator();

    const char* strategies[] = { "Shortest Path (BFS)", "Lowest Risk (Dijkstra)", "High Value Target" };
    ImGui::Combo("Strategy", &selectedStrategy_, strategies, IM_ARRAYSIZE(strategies));

    if (UI::SquareButton("EXECUTE SIMULATION", ImVec2(200, 30))) {
        std::unique_ptr<AttackStrategy> strategy;
        if (selectedStrategy_ == 0) strategy = std::make_unique<ShortestPathStrategy>();
        else if (selectedStrategy_ == 1) strategy = std::make_unique<LowestRiskStrategy>();
        else strategy = std::make_unique<HighValueTargetStrategy>();

        // Run against the backend network
        PathResult res = strategy->execute(*net, "internet", "crown");
        
        if (res.reachable) {
            lastPath_ = "";
            for (size_t i = 0; i < res.assetIds.size(); ++i) {
                lastPath_ += res.assetIds[i];
                if (i < res.assetIds.size() - 1) lastPath_ += " -> ";
            }
        } else {
            lastPath_ = "Target unreachable.";
        }
    }

    ImGui::Dummy(ImVec2(0, 10));
    ImGui::Text("SIMULATION OUTPUT:");
    ImGui::PushStyleColor(ImGuiCol_ChildBg, Theme::ColorBackground);
    ImGui::BeginChild("Output", ImVec2(0, 100), true);
    ImGui::TextWrapped("%s", lastPath_.c_str());
    ImGui::EndChild();
    ImGui::PopStyleColor();
}

} // namespace gui
} // namespace deadlock