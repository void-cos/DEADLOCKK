#pragma once
#include <string>

namespace deadlock {
namespace gui {


class Application;

class TitleScreen {
public:
    TitleScreen() = default;

    
    void render(Application& app);

private:
    bool showSettings_ = false;
    bool showContinueWarning_ = false;
};

} 
} 