#include "deadlock/gui/windows/NetworkWindow.hpp"
#include "deadlock/gui/Theme.hpp"
#include "deadlock/AttackAnalyzer.hpp"
#include <imgui.h>
#include <unordered_map>

namespace deadlock {
namespace gui {

void NetworkWindow::render(Application& app) {
    const Network& net = app.getActiveNetwork();

    ImGui::TextColored(Theme::ColorTextBright, "%s", app.getScenarioName().c_str());
    ImGui::TextWrapped("%s", app.getScenarioDesc().c_str());
    ImGui::Separator();
    
    static int pathMode = 0; // 0=None, 1=BFS, 2=Dijkstra
    ImGui::Combo("Highlight Path", &pathMode, "None\0BFS Shortest\0Dijkstra Lowest Risk\0");
    ImGui::Separator();

    // Responsive coordinate mapping
    std::unordered_map<std::string, ImVec2> positions = {
        {"internet", ImVec2(0.05f, 0.5f)},
        {"fw",       ImVec2(0.20f, 0.5f)},
        {"web",      ImVec2(0.40f, 0.2f)},
        {"ws",       ImVec2(0.40f, 0.8f)},
        {"app",      ImVec2(0.60f, 0.2f)},
        {"backup",   ImVec2(0.60f, 0.8f)},
        {"db",       ImVec2(0.75f, 0.5f)},
        {"crown",    ImVec2(0.90f, 0.5f)}
    };

    ImVec2 p = ImGui::GetCursorScreenPos();
    ImVec2 avail = ImGui::GetContentRegionAvail();
    avail.y = min(avail.y, 300.0f); // Keep graph contained

    ImDrawList* draw_list = ImGui::GetWindowDrawList();

    // Determine paths
    auto bfs = AttackAnalyzer::findFewestConnections(net, "internet", "crown");
    auto dij = AttackAnalyzer::findLowestCost(net, "internet", "crown");

    // 1. Draw Connections
    for (const auto& conn : net.getAllConnections()) {
        if (!conn.isEnabled()) continue;
        
        ImVec2 p1 = ImVec2(p.x + positions[conn.getFrom()].x * avail.x, p.y + positions[conn.getFrom()].y * avail.y);
        ImVec2 p2 = ImVec2(p.x + positions[conn.getTo()].x * avail.x, p.y + positions[conn.getTo()].y * avail.y);
        
        ImU32 lineColor = ImGui::GetColorU32(Theme::ColorBorder);
        float thickness = 2.0f;

        // Highlight logic
        auto isInPath = [](const std::vector<std::string>& path, const std::string& a, const std::string& b) {
            for (size_t i = 0; i < path.size() - 1; ++i) {
                if (path[i] == a && path[i+1] == b) return true;
            }
            return false;
        };

        if (pathMode == 1 && isInPath(bfs.assetIds, conn.getFrom(), conn.getTo())) {
            lineColor = ImGui::GetColorU32(ImVec4(1, 1, 0, 1)); thickness = 3.0f;
        } else if (pathMode == 2 && isInPath(dij.assetIds, conn.getFrom(), conn.getTo())) {
            lineColor = ImGui::GetColorU32(Theme::ColorSuccess); thickness = 3.0f;
        }

        draw_list->AddLine(p1, p2, lineColor, thickness);
    }

    // 2. Draw Assets
    for (const auto& asset : net.getAssets()) {
        ImVec2 pos = ImVec2(p.x + positions[asset->getId()].x * avail.x, p.y + positions[asset->getId()].y * avail.y);
        
        ImU32 color = ImGui::GetColorU32(Theme::ColorSuccess);
        if (asset->getType() == AssetType::CriticalTarget) color = ImGui::GetColorU32(Theme::ColorDanger);
        else if (asset->cumulativeRisk() > 50) color = ImGui::GetColorU32(ImVec4(1.0f, 0.8f, 0.0f, 1.0f));

        draw_list->AddCircleFilled(pos, 12.0f, color);
        draw_list->AddCircle(pos, 12.0f, IM_COL32_WHITE, 0, 1.0f);
        
        ImVec2 textSize = ImGui::CalcTextSize(asset->getId().c_str());
        draw_list->AddText(ImVec2(pos.x - textSize.x/2, pos.y + 16), ImGui::GetColorU32(Theme::ColorText), asset->getId().c_str());
    }
    ImGui::Dummy(ImVec2(avail.x, avail.y));
}

}} // namespace