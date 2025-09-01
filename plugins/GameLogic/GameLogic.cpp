#include "Engine/Module.hpp"
#include <iostream>

#include "Engine/Export.hpp"

namespace GameLogic
{
    class GameLogicModule : public Engine::IModule {
    public:
        std::string GetName() const override { return "GameLogic"; }
        void OnUpdate(float dt) override { std::cout << "[GameLogic] Updating dt=" << dt << std::endl; }
    };
}

extern "C" ENGINE_API Engine::IModule* CreateModule() { return new GameLogic::GameLogicModule(); }
extern "C" ENGINE_API void DestroyModule(Engine::IModule* m) { delete m; }
