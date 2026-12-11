#include <cassert> // <-- ADD THIS LINE
#include "deadlock/gui/Application.hpp"
#include <iostream>

using namespace std;
using namespace deadlock::gui;

int main() {
    Application app;
    
    if (!app.init()) {
        cerr << "Failed to initialize GUI application.\n";
        return 1;
    }
    
    app.run();
    
    return 0;
}