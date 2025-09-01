#include <Engine/Tests.hpp>
#include <iostream>

namespace Engine::Testing {
    inline auto RunModuleTests(Engine::IModule* module) -> void
    {
        std::cout << "[GameLogic Tests] Custom checks for "
            << module->GetName() << std::endl;
        // TODO: добавить тесты
    }
}
