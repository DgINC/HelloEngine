#pragma once
#include <Engine/Module.hpp>
#include <iostream>
#include <chrono>
#include <thread>
#include <Engine/Export.hpp>

namespace Engine::Testing
{
    // Callback для плагинов. Можно переопределить в Tests.cpp
    extern "C" ENGINE_API inline auto RunModuleTests(Engine::IModule* /*module*/) -> void;
}
