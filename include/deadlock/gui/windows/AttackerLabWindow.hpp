#pragma once
#include "deadlock/gui/Application.hpp"
#include <memory>

namespace deadlock {
namespace gui {
class AttackerLabWindow {
public:
    void render(Application& app);
private:
    int selectedStrategy_ = 0;
    std::string lastPath_ = "No simulation run.";
};
} // namespace gui
} // namespace deadlock