#include "Engine/ModuleManager.hpp"
#include <iostream>
#include <filesystem>

#if defined(_WIN32)
    #include <windows.h>
    #define LOAD_LIBRARY(p) LoadLibraryA(p)
    #define GET_PROC(lib, name) GetProcAddress((HMODULE)lib, name)
    #define CLOSE_LIBRARY(lib) FreeLibrary((HMODULE)lib)
#else
    #include <dlfcn.h>
    #define LOAD_LIBRARY(p) dlopen(p, RTLD_NOW)
    #define GET_PROC(lib, name) dlsym(lib, name)
    #define CLOSE_LIBRARY(lib) dlclose(lib)
#endif

namespace fs = std::filesystem;

namespace Engine {

ModuleManager& ModuleManager::Instance() {
    static ModuleManager inst;
    return inst;
}

bool ModuleManager::LoadModule(const std::string& path) {
    std::cout << "[ModuleManager] Loading: " << path << std::endl;
    void* lib = LOAD_LIBRARY(path.c_str());
    if (!lib) {
        std::cerr << "[ModuleManager] Failed to load: " << path << std::endl;
        return false;
    }

    auto createFn = reinterpret_cast<CreateModuleFn>(GET_PROC(lib, "CreateModule"));
    auto destroyFn = reinterpret_cast<DestroyModuleFn>(GET_PROC(lib, "DestroyModule"));
    if (!createFn || !destroyFn) {
        std::cerr << "[ModuleManager] Missing CreateModule/DestroyModule in: " << path << std::endl;
        CLOSE_LIBRARY(lib);
        return false;
    }

    Engine::IModule* instance = createFn();
    if (!instance) {
        std::cerr << "[ModuleManager] CreateModule returned null for: " << path << std::endl;
        CLOSE_LIBRARY(lib);
        return false;
    }

    std::string name = instance->GetName();
    ModuleInfo info;
    info.handle = lib;
    info.instance = instance;
    info.destroy = destroyFn;
    info.lastWriteTime = fs::last_write_time(path);
    info.path = path;

    // if same name loaded, unload first
    if (modules.find(name) != modules.end()) {
        UnloadModule(name);
    }

    modules[name] = info;
    std::cout << "[ModuleManager] Loaded module: " << name << std::endl;
    return true;
}

bool ModuleManager::UnloadModule(const std::string& name) {
    auto it = modules.find(name);
    if (it == modules.end()) return false;

    ModuleInfo &info = it->second;
    if (info.instance && info.destroy) {
        info.destroy(info.instance);
    }
    if (info.handle) {
        CLOSE_LIBRARY(info.handle);
    }
    std::cout << "[ModuleManager] Unloaded module: " << name << std::endl;
    modules.erase(it);
    return true;
}

IModule* ModuleManager::GetModule(const std::string& name) {
    auto it = modules.find(name);
    if (it != modules.end()) return it->second.instance;
    return nullptr;
}

std::unordered_map<std::string, std::filesystem::file_time_type> ModuleManager::GetLoadedModules() const {
    std::unordered_map<std::string, std::filesystem::file_time_type> result;
    for (auto &kv : modules) result[kv.first] = kv.second.lastWriteTime;
    return result;
}

} // namespace Engine
