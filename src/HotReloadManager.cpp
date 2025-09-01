#include "Engine/HotReloadManager.hpp"
#include "Engine/ModuleManager.hpp"
#include <iostream>
#include <filesystem>

namespace fs = std::filesystem;

namespace Engine {

HotReloadManager::HotReloadManager(ModuleManager& manager)
    : moduleManager(manager),
      lastCheck(std::chrono::steady_clock::now()) {}

void HotReloadManager::Tick() {
    auto now = std::chrono::steady_clock::now();
    if (now - lastCheck < std::chrono::seconds(1)) return;
    lastCheck = now;

    auto loaded = moduleManager.GetLoadedModules();
    for (auto &kv : loaded) {
        const auto &name = kv.first;
        auto oldTime = kv.second;
        std::string path = std::string("plugins/") + name + "/" + name;
#ifdef _WIN32
        path += ".dll";
#else
        path += ".so";
#endif
        try {
            if (fs::exists(path)) {
                auto newTime = fs::last_write_time(path);
                if (newTime > oldTime) {
                    std::cout << "[HotReload] Detected change in " << name << ", reloading\n";
                    moduleManager.UnloadModule(name);
                    moduleManager.LoadModule(path);
                }
            }
        } catch (...) {
            // ignore fs errors
        }
    }
}

} // namespace Engine
