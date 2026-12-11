#pragma once
#include "deadlock/gui/Application.hpp"
namespace deadlock { namespace gui {
class ReportsWindow { public: void render(Application& app); };
class ReplayWindow { public: void render(Application& app); };
class ProjectsWindow { public: void render(Application& app); };
}}