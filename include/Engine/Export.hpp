#pragma once

#if defined(_WIN32) || defined(_WIN64)
    #define ENGINE_API __declspec(dllexport)
#elif defined(__GNUC__) || defined(__clang__)
    #define ENGINE_API __attribute__((visibility("default")))
#else
    #define ENGINE_API
#endif
