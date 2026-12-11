#include "deadlock/gui/Application.hpp"
#include "deadlock/gui/TitleScreen.hpp"
#include "deadlock/gui/Desktop.hpp"
#include "deadlock/gui/Theme.hpp"
#include "deadlock/gui/UI.hpp"
#include "deadlock/SampleNetworks.hpp"
#include "deadlock/AttackAnalyzer.hpp"
#include <imgui.h>
#include <backends/imgui_impl_sdl3.h>
#include <backends/imgui_impl_sdlrenderer3.h>
#include <iostream>
#include <cstdlib>
#include <fstream>
#include <cassert>
#include <ctime> 

using namespace std;

namespace deadlock {
namespace gui {

Application::Application() {}
Application::~Application() { cleanup(); }

bool Application::init() {
    srand(time(NULL));
    if (!SDL_Init(SDL_INIT_VIDEO)) return false;
    window_ = SDL_CreateWindow("DEADLOCK - System Terminal", 1280, 720, SDL_WINDOW_RESIZABLE);
    if (!window_) return false;
    renderer_ = SDL_CreateRenderer(window_, nullptr);
    if (!renderer_) return false;

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    Theme::LoadFonts();
    Theme::Apply();
    ImGui_ImplSDL3_InitForSDLRenderer(window_, renderer_);
    ImGui_ImplSDLRenderer3_Init(renderer_);

    titleScreen_ = new TitleScreen();
    desktop_ = new Desktop();
    running_ = true;
    return true;
}

void Application::startNewSimulation() {
    net_ = make_unique<Network>(makeCorporateHQ());
    sim_ = make_unique<DefenseSimulator>(*net_);
    
    scenarioName_ = "CORPORATE HQ NETWORK";
    scenarioDesc_ = "A simulated corporate infrastructure containing edge firewalls, public web servers, internal databases, and a protected vault system.";
    
    sim_->logEvent("Simulation started. " + scenarioName_ + " loaded.");
    sim_->logEvent("Network analyzed. Threat matrix initialized.");
    
    currentScreen_ = AppScreen::Desktop;
    simState_ = SimState::None;
    warningPending_ = true;
    warningShown_ = false;
    securedNotified_ = false;
    meltdownTimer_ = 0.0f;
    meltdownStage_ = 0;
}

void Application::loadSimulationFromFile(const std::string& filename) {
    startNewSimulation();
    std::ifstream file(filename);
    if (!file.is_open()) return;
    std::string assetId, vulnId;
    while (file >> assetId >> vulnId) {
        if (sim_) sim_->applyPatch(assetId, vulnId);
    }
    sim_->logEvent("Loaded saved state from " + filename);
}

void Application::onAppOpened() {
    if (warningPending_ && !warningShown_) {
        simState_ = SimState::WarningInitial;
        warningShown_ = true;
        warningPending_ = false;
    }
}

void Application::run() {
    while (running_) {
        handleEvents();
        render();
    }
}

void Application::handleEvents() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        ImGui_ImplSDL3_ProcessEvent(&event);
        if (event.type == SDL_EVENT_QUIT) running_ = false;
        if (event.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED && event.window.windowID == SDL_GetWindowID(window_)) running_ = false;
    }
}

void Application::render() {
    ImGui_ImplSDLRenderer3_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();

    ImGuiIO& io = ImGui::GetIO();

    if (currentScreen_ == AppScreen::Title && titleScreen_) {
        titleScreen_->render(*this);
    } 
    else if (currentScreen_ == AppScreen::Desktop && desktop_) {
        if (simState_ == SimState::Meltdown) {
            meltdownTimer_ += io.DeltaTime;
            if (meltdownTimer_ < 1.5f) meltdownStage_ = 1;
            else if (meltdownTimer_ < 3.5f) meltdownStage_ = 2;
            else if (meltdownTimer_ < 5.0f) meltdownStage_ = 3;
            else if (meltdownTimer_ < 6.5f) meltdownStage_ = 4;
            else if (meltdownTimer_ < 7.5f) meltdownStage_ = 5; 
            else meltdownStage_ = 6; 
        } else {
            meltdownStage_ = 0;
        }

        desktop_->render(*this, io.DeltaTime, meltdownTimer_, meltdownStage_);
        checkSimulationStatus();
    }

    if (simState_ == SimState::WarningInitial || simState_ == SimState::WarningIgnore1 || 
        simState_ == SimState::WarningIgnore2 || simState_ == SimState::WarningIgnore3) {
        renderWarningOverlay();
    }
    else if (simState_ == SimState::Meltdown) renderMeltdownOverlay();
    else if (simState_ == SimState::Credits) renderCreditsOverlay();
    else if (simState_ == SimState::Secured) renderSecuredOverlay();

    ImGui::Render();
    SDL_SetRenderDrawColor(renderer_, 5, 10, 5, 255);
    SDL_RenderClear(renderer_);
    ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(), renderer_);
    SDL_RenderPresent(renderer_);
}

void Application::renderWarningOverlay() {
    ImGuiIO& io = ImGui::GetIO();
    ImGui::GetBackgroundDrawList()->AddRectFilled(ImVec2(0, 0), io.DisplaySize, IM_COL32(0, 0, 0, 180));
    
    // Use Appearing so it centers initially, but user can drag it
    ImGui::SetNextWindowPos(ImVec2(io.DisplaySize.x * 0.5f, io.DisplaySize.y * 0.5f), ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
    ImGui::SetNextWindowSize(ImVec2(450, 0), ImGuiCond_Appearing);
    
    ImGui::PushStyleColor(ImGuiCol_TitleBgActive, Theme::ColorDanger);
    ImGui::PushStyleColor(ImGuiCol_Border, Theme::ColorDanger);
    
    ImGui::Begin("WARNING###WarningPopup", nullptr, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize);
    ImGui::Dummy(ImVec2(0, 10));
    ImGui::PushTextWrapPos(ImGui::GetCursorPosX() + 420.0f); 

    if (simState_ == SimState::WarningInitial) {
        ImGui::TextColored(Theme::ColorTextBright, "You're in great danger"); ImGui::SameLine(); ImGui::TextDisabled(";-)");
        ImGui::Dummy(ImVec2(0, 20));
        if (UI::SquareButton("SHOW##init", ImVec2(180, 40))) { simState_ = SimState::None; if (desktop_) desktop_->openWindow(AppType::Network); }
        ImGui::SameLine();
        if (UI::SquareButton("IGNORE##init", ImVec2(180, 40))) simState_ = SimState::WarningIgnore1;
    } 
    else if (simState_ == SimState::WarningIgnore1) {
        ImGui::TextColored(Theme::ColorTextBright, "Are you sure? :("); ImGui::Dummy(ImVec2(0, 20));
        if (UI::SquareButton("YES##1", ImVec2(180, 40))) simState_ = SimState::WarningIgnore2;
        ImGui::SameLine();
        if (UI::SquareButton("SHOW##1", ImVec2(180, 40))) simState_ = SimState::None;
    }
    else if (simState_ == SimState::WarningIgnore2) {
        ImGui::TextColored(Theme::ColorTextBright, "I wouldn't do that if I were you Xb"); ImGui::Dummy(ImVec2(0, 20));
        if (UI::SquareButton("CONTINUE##2", ImVec2(180, 40))) simState_ = SimState::WarningIgnore3;
        ImGui::SameLine();
        if (UI::SquareButton("SHOW##2", ImVec2(180, 40))) simState_ = SimState::None;
    }
    else if (simState_ == SimState::WarningIgnore3) {
        ImGui::TextColored(Theme::ColorTextBright, "As you wish XD"); ImGui::Dummy(ImVec2(0, 20));
        if (UI::SquareButton("PROCEED##3", ImVec2(180, 40))) { simState_ = SimState::Meltdown; meltdownTimer_ = 0.0f; meltdownStage_ = 1; }
    }
    ImGui::PopTextWrapPos(); ImGui::End(); ImGui::PopStyleColor(2);
}

void Application::renderMeltdownOverlay() {
    ImGuiIO& io = ImGui::GetIO();
    ImDrawList* draw_list = ImGui::GetForegroundDrawList();
    if (meltdownStage_ >= 1 && meltdownStage_ <= 4) {
        for (int i = 0; i < meltdownStage_ * 2; ++i) {
            float y = (rand() % 2 == 0) ? (rand() % 15) : (io.DisplaySize.y - (rand() % 15));
            float x = static_cast<float>(rand() % static_cast<int>(io.DisplaySize.x));
            float w = static_cast<float>(rand() % 200 + 50);
            ImU32 color = (rand() % 3 == 0) ? ImGui::GetColorU32(Theme::ColorDanger) : ImGui::GetColorU32(Theme::ColorSuccess);
            draw_list->AddRectFilled(ImVec2(x, y), ImVec2(x + w, y + 2), color);
        }
    }
    if (meltdownStage_ == 6) {
        draw_list->AddRectFilled(ImVec2(0, 0), io.DisplaySize, IM_COL32(0, 0, 0, 100));
        ImGui::SetNextWindowPos(ImVec2(io.DisplaySize.x * 0.5f, io.DisplaySize.y * 0.5f), ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
        ImGui::SetNextWindowSize(ImVec2(400, 0), ImGuiCond_Appearing);
        ImGui::PushStyleColor(ImGuiCol_TitleBgActive, Theme::ColorFrameBg);
        ImGui::PushStyleColor(ImGuiCol_Border, Theme::ColorText);
        ImGui::Begin("SYSTEM MESSAGE###Terminate", nullptr, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize);
        ImGui::Dummy(ImVec2(0, 10));
        ImGui::SetWindowFontScale(1.2f); ImGui::TextColored(Theme::ColorTextBright, "SESSION TERMINATED"); ImGui::SetWindowFontScale(1.0f);
        ImGui::Dummy(ImVec2(0, 10)); ImGui::TextWrapped("The simulation has been terminated.");
        ImGui::Dummy(ImVec2(0, 20));
        if (UI::SquareButton("OK", ImVec2(100, 30))) simState_ = SimState::Credits;
        ImGui::End(); ImGui::PopStyleColor(2);
    }
}

void Application::renderCreditsOverlay() {
    ImGuiIO& io = ImGui::GetIO();
    ImGui::GetBackgroundDrawList()->AddRectFilled(ImVec2(0, 0), io.DisplaySize, IM_COL32(0, 0, 0, 200));
    ImGui::SetNextWindowPos(ImVec2(io.DisplaySize.x * 0.5f, io.DisplaySize.y * 0.5f), ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
    ImGui::SetNextWindowSize(ImVec2(450, 0), ImGuiCond_Appearing);
    ImGui::PushStyleColor(ImGuiCol_TitleBgActive, Theme::ColorFrameBg);
    ImGui::PushStyleColor(ImGuiCol_Border, Theme::ColorBorder);
    ImGui::Begin("CREDITS###CreditsPopup", nullptr, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize);
    ImGui::Dummy(ImVec2(0, 10));
    
    float winWidth = ImGui::GetWindowWidth();
    auto centerText = [winWidth](const char* text, ImVec4 color) {
        ImGui::SetCursorPosX((winWidth - ImGui::CalcTextSize(text).x) * 0.5f);
        ImGui::TextColored(color, "%s", text);
    };

    centerText("INNOVATION UNIVERSITY", Theme::ColorTextBright);
    ImGui::Dummy(ImVec2(0, 10)); centerText("DEADLOCK", Theme::ColorSuccess);
    ImGui::Dummy(ImVec2(0, 15)); centerText("PRESENTED BY", Theme::ColorText);
    ImGui::Dummy(ImVec2(0, 5)); centerText("Rodina Ibrahim", Theme::ColorText); centerText("25030531", Theme::ColorTextDisabled);
    ImGui::Dummy(ImVec2(0, 5)); centerText("Salma Mohamed", Theme::ColorText); centerText("25030132", Theme::ColorTextDisabled);
    ImGui::Dummy(ImVec2(0, 5)); centerText("Rawan Mohamed", Theme::ColorText); centerText("25030098", Theme::ColorTextDisabled);
    ImGui::Dummy(ImVec2(0, 15)); centerText("Thanks for your time :)", Theme::ColorTextBright); ImGui::Dummy(ImVec2(0, 15));
    
    ImGui::SetCursorPosX((winWidth - 200.0f) * 0.5f);
    if (UI::SquareButton("YOU'RE WELCOME", ImVec2(200, 35))) { currentScreen_ = AppScreen::Title; simState_ = SimState::None; }
    ImGui::Dummy(ImVec2(0, 10)); ImGui::End(); ImGui::PopStyleColor(2);
}

void Application::checkSimulationStatus() {
    if (simState_ != SimState::None || securedNotified_ || !net_ || !sim_) return;
    auto path = AttackAnalyzer::findLowestCost(sim_->getCurrentNetwork(), "internet", "crown");
    if (!path.reachable) { simState_ = SimState::Secured; securedNotified_ = true; }
}

void Application::renderSecuredOverlay() {
    ImGuiIO& io = ImGui::GetIO();
    ImGui::GetBackgroundDrawList()->AddRectFilled(ImVec2(0, 0), io.DisplaySize, IM_COL32(0, 0, 0, 150));
    ImGui::SetNextWindowPos(ImVec2(io.DisplaySize.x * 0.5f, io.DisplaySize.y * 0.5f), ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
    ImGui::SetNextWindowSize(ImVec2(450, 0), ImGuiCond_Appearing);
    ImGui::PushStyleColor(ImGuiCol_TitleBgActive, Theme::ColorSuccess);
    ImGui::PushStyleColor(ImGuiCol_Border, Theme::ColorSuccess);
    ImGui::Begin("SYSTEM SECURED###SecurePopup", nullptr, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize);
    ImGui::Dummy(ImVec2(0, 10));
    ImGui::SetWindowFontScale(1.5f); ImGui::TextColored(Theme::ColorSuccess, "Danger has been eliminated 0;)"); ImGui::SetWindowFontScale(1.0f);
    ImGui::Dummy(ImVec2(0, 20)); ImGui::TextWrapped("All entry points to the critical assets have been secured.");
    ImGui::Dummy(ImVec2(0, 20));
    if (UI::SquareButton("ACKNOWLEDGE", ImVec2(200, 40))) simState_ = SimState::None;
    ImGui::End(); ImGui::PopStyleColor(2);
}

void Application::cleanup() {
    if (titleScreen_) { delete titleScreen_; titleScreen_ = nullptr; }
    if (desktop_) { delete desktop_; desktop_ = nullptr; }
    if (renderer_) {
        ImGui_ImplSDLRenderer3_Shutdown(); ImGui_ImplSDL3_Shutdown(); ImGui::DestroyContext();
        SDL_DestroyRenderer(renderer_); renderer_ = nullptr;
    }
    if (window_) { SDL_DestroyWindow(window_); window_ = nullptr; }
    SDL_Quit();
}

} // namespace gui
} // namespace deadlock