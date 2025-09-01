#include "Engine/Core.hpp"
#include <iostream>

int main() {
    std::cout << "[HelloEngine] Starting...\n";
    Engine::Core engine;
    engine.Run();
    std::cout << "[HelloEngine] Exiting...\n";
    return 0;
}
