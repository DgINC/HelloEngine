#pragma once
#include "ModuleManager.hpp"
#include <chrono>

namespace Engine {

    class HotReloadManager {
    public:
        HotReloadManager(ModuleManager& manager);

        void Tick();

    private:
        ModuleManager& moduleManager;
        std::chrono::steady_clock::time_point lastCheck;
    };

}
