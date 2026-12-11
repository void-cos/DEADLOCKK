#include "deadlock/gui/windows/SimpleWindows.hpp"
#include "deadlock/gui/Application.hpp"
#include "deadlock/gui/Theme.hpp"
#include "deadlock/gui/UI.hpp"
#include <imgui.h>
#include <fstream>

namespace deadlock { namespace gui {

void ReplayWindow::render(Application& app) {
    DefenseSimulator* sim = app.getSimulator();
    if (!sim) return;

    const auto& log = sim->getEventLog();
    static int currentEvent = -1;

    ImGui::Text("SIMULATION REPLAY");
    ImGui::Separator();

    if (log.empty()) { ImGui::TextColored(Theme::ColorDanger, "No events recorded yet."); return; }
    if (currentEvent == -1 || currentEvent >= (int)log.size()) currentEvent = (int)log.size() - 1;

    if (UI::SquareButton("PREV", ImVec2(80, 30)) && currentEvent > 0) currentEvent--;
    ImGui::SameLine();
    if (UI::SquareButton("NEXT", ImVec2(80, 30)) && currentEvent < (int)log.size() - 1) currentEvent++;
    
    ImGui::Dummy(ImVec2(0, 10));
    ImGui::Text("Event %d / %d", currentEvent + 1, (int)log.size());
    ImGui::TextWrapped("> %s", log[currentEvent].c_str());
}

void ReportsWindow::render(Application& app) {
    const Network& net = app.getActiveNetwork();
    ImGui::Text("SYSTEM REPORT: %s", app.getScenarioName().c_str());
    ImGui::Separator();
    ImGui::Text("Network Size: %d Assets, %d Connections", (int)net.getAssets().size(), (int)net.getAllConnections().size());
    
    int activeVulns = 0; int patchedVulns = 0;
    for (const auto& a : net.getAssets()) {
        for (const auto& v : a->getVulnerabilities()) { if (v.isPatched()) patchedVulns++; else activeVulns++; }
    }
    ImGui::Text("Vulnerabilities: %d Active, %d Patched", activeVulns, patchedVulns);
    
    ImGui::Dummy(ImVec2(0, 10)); ImGui::TextColored(Theme::ColorTextBright, "RECENT ACTIONS:");
    const auto& log = app.getSimulator()->getEventLog();
    for (size_t i = 0; i < min(log.size(), (size_t)5); ++i) ImGui::BulletText("%s", log[i].c_str());
}

void ProjectsWindow::render(Application& app) {
    ImGui::Text("PROJECT FILES");
    ImGui::Separator();
    
    static char filenameBuffer[128] = "project_save.sim";
    ImGui::InputText("Filename", filenameBuffer, IM_ARRAYSIZE(filenameBuffer));
    
    ImGui::Dummy(ImVec2(0, 10));
    
    if (UI::SquareButton("SAVE PROJECT", ImVec2(150, 30))) {
        std::ofstream file(filenameBuffer);
        if (file.is_open()) {
            const Network& net = app.getActiveNetwork();
            for (const auto& a : net.getAssets()) {
                for (const auto& v : a->getVulnerabilities()) {
                    if (v.isPatched()) file << a->getId() << " " << v.getId() << "\n";
                }
            }
            file.close();
            app.getSimulator()->logEvent("Saved project to " + std::string(filenameBuffer));
        }
    }
    ImGui::SameLine();
    if (UI::SquareButton("LOAD PROJECT", ImVec2(150, 30))) {
        app.loadSimulationFromFile(filenameBuffer);
    }
    
    ImGui::Dummy(ImVec2(0, 10));
    ImGui::TextDisabled("Save files are stored in the application directory.");
}

}}