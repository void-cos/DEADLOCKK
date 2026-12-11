#pragma once
#include <SDL3/SDL.h>
#include <string>
#include <memory>
#include "deadlock/Network.hpp"
#include "deadlock/DefenseSimulator.hpp"

namespace deadlock {
namespace gui {

class TitleScreen;
class Desktop;

enum class AppScreen { Title, Desktop };
enum class SimState {
    None, WarningInitial, WarningIgnore1, WarningIgnore2, WarningIgnore3, Meltdown, Credits, Secured
};

class Application {
public:
    Application();
    ~Application();

    bool init();
    void run();
    void cleanup();

    void startNewSimulation();
    void loadSimulationFromFile(const std::string& filename);
    void stop() { running_ = false; }

    Network* getNetwork() { return net_.get(); }
    DefenseSimulator* getSimulator() { return sim_.get(); }
    const Network& getActiveNetwork() const { return sim_ ? sim_->getCurrentNetwork() : *net_; }

    std::string getScenarioName() const { return scenarioName_; }
    std::string getScenarioDesc() const { return scenarioDesc_; }

    SimState getSimState() const { return simState_; }
    void setSimState(SimState state) { simState_ = state; }
    void onAppOpened();

private:
    void handleEvents();
    void render();
    void renderWarningOverlay();
    void renderMeltdownOverlay();
    void renderCreditsOverlay();
    void renderSecuredOverlay();
    void checkSimulationStatus();

    SDL_Window* window_ = nullptr;
    SDL_Renderer* renderer_ = nullptr;
    bool running_ = false;
    
    AppScreen currentScreen_ = AppScreen::Title;
    SimState simState_ = SimState::None;
    
    bool warningPending_ = false;
    bool warningShown_ = false;
    bool securedNotified_ = false;
    float meltdownTimer_ = 0.0f;
    int meltdownStage_ = 0;

    std::string scenarioName_ = "Unknown";
    std::string scenarioDesc_ = "No description available.";

    TitleScreen* titleScreen_ = nullptr;
    Desktop* desktop_ = nullptr;

    std::unique_ptr<Network> net_;
    std::unique_ptr<DefenseSimulator> sim_;
};

} // namespace gui
} // namespace deadlock