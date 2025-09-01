#include "Engine/Module.hpp"
#include <iostream>
#include <Engine/Export.hpp>

class PhysicsModule : public Engine::IModule {
public:
    std::string GetName() const override { return "Physics"; }
    void OnUpdate(float dt) override { std::cout << "[Physics] Updating dt=" << dt << std::endl; }
};

extern "C" ENGINE_API Engine::IModule* CreateModule() { return new PhysicsModule(); }
extern "C" ENGINE_API void DestroyModule(Engine::IModule* m) { delete m; }
