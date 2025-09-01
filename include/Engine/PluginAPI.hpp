#pragma once
#include "Export.hpp"

#ifdef __cplusplus
extern "C" {
#endif

ENGINE_API Engine::IModule* CreateModule();
ENGINE_API void DestroyModule(Engine::IModule*);

#ifdef __cplusplus
}
#endif
