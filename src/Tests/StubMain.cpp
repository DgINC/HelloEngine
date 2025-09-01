#include <Engine/Tests.hpp>
#include <Engine/Export.hpp>

// Подтянется из конкретного плагина
extern "C" ENGINE_API Engine::IModule* CreateModule();
extern "C" ENGINE_API void DestroyModule(Engine::IModule*);

int main() {
    using namespace Engine;

    std::cout << "[Stub] Starting plugin test environment\n";

    IModule* module = CreateModule();
    if (!module) {
        std::cerr << "[Stub] Failed to create module\n";
        return 1;
    }

    std::cout << "[Stub] Loaded module: " << module->GetName() << "\n";

    // Базовый цикл
    for (int i = 0; i < 5; ++i) {
        float dt = 0.016f;
        module->OnUpdate(dt);
        std::this_thread::sleep_for(std::chrono::milliseconds(16));
    }

    // Запуск кастомных тестов плагина
    Engine::Testing::RunModuleTests(module);

    DestroyModule(module);
    std::cout << "[Stub] Module destroyed, exiting\n";
    return 0;
}
