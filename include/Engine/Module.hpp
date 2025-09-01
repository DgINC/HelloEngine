#pragma once
#include <string>

namespace Engine {

    class IModule {
    public:
        virtual ~IModule() = default;
        virtual std::string GetName() const = 0;
        virtual void OnUpdate(float dt) = 0;
    };

    using CreateModuleFn = IModule* (*)();
    using DestroyModuleFn = void (*)(IModule*);
}
