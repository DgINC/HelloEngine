#include "Engine/Core.hpp"
#include "Engine/ModuleManager.hpp"
#include <thread>
#include <chrono>
#include <iostream>
#include <filesystem>

namespace Engine {

Core::Core()
    : moduleManager(ModuleManager::Instance())
    , hotReloadManager(moduleManager)
{
    crashHandler.Install();
    std::cout << "[Engine] Core initialized\n";
}

Core::~Core() {
    std::cout << "[Engine] Core shutting down\n";
}

void Core::Run() {
    // load plugins in plugins/ folder next to executable (plugins copied by CMake)
    namespace fs = std::filesystem;
    fs::path pluginsDir = fs::path("plugins");
    if (fs::exists(pluginsDir) && fs::is_directory(pluginsDir)) {
        for (auto &p : fs::directory_iterator(pluginsDir)) {
            if (!p.is_regular_file()) continue;
#ifdef _WIN32
            if (p.path().extension() == ".dll")
#else
            if (p.path().extension() == ".so")
#endif
            {
                moduleManager.LoadModule(p.path().string());
            }
        }
    } else {
        std::cout << "[Engine] plugins/ folder not found near executable\n";
    }

    while (running) {
        hotReloadManager.Tick();

        // iterate loaded modules and call update
        for (auto& kv : moduleManager.GetLoadedModules()) {
            auto name = kv.first;
            if (auto mod = moduleManager.GetModule(name)) {
                mod->OnUpdate(0.016f);
            }
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(16));
    }
}

} // namespace Engine
