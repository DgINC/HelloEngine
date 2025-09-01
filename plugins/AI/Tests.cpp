#include <Engine/Tests.hpp>
#include <iostream>

namespace Engine::Testing {
    void RunModuleTests(Engine::IModule* module) {
        std::cout << "[GameLogic Tests] Custom checks for "
            << module->GetName() << std::endl;
        // TODO: добавить тесты
    }
}
