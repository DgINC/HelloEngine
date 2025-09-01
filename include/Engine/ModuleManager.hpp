#pragma once
#include "Module.hpp"
#include <unordered_map>
#include <filesystem>
#include <string>

namespace Engine {

    class ModuleManager {
    public:
        static ModuleManager& Instance();

        bool LoadModule(const std::string& path);
        bool UnloadModule(const std::string& name);

        IModule* GetModule(const std::string& name);
        std::unordered_map<std::string, std::filesystem::file_time_type> GetLoadedModules() const;

    private:
        ModuleManager() = default;

        struct ModuleInfo {
            void* handle = nullptr;
            IModule* instance = nullptr;
            DestroyModuleFn destroy = nullptr;
            std::filesystem::file_time_type lastWriteTime;
            std::string path;
        };

        std::unordered_map<std::string, ModuleInfo> modules;
    };

}
