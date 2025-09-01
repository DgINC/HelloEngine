#pragma once
#include "CrashHandler.hpp"
#include "ModuleManager.hpp"
#include "HotReloadManager.hpp"

namespace Engine {

class Core {
public:
    Core();
    ~Core();

    void Run();

private:
    CrashHandler crashHandler;
    ModuleManager& moduleManager;
    HotReloadManager hotReloadManager;
    bool running = true;
};

} // namespace Engine
