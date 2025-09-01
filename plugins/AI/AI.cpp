#include "Engine/Module.hpp"
#include <iostream>

#include "Engine/Export.hpp"

class AIModule : public Engine::IModule {
public:
    std::string GetName() const override { return "AI"; }
    void OnUpdate(float dt) override { std::cout << "[AI] Updating dt=" << dt << std::endl; }
};

extern "C" ENGINE_API Engine::IModule* CreateModule() { return new AIModule(); }
extern "C" ENGINE_API void DestroyModule(Engine::IModule* m) { delete m; }
