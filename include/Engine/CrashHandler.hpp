#pragma once
#include <string>

namespace Engine {
    class CrashHandler {
    public:
        CrashHandler() = default;
        ~CrashHandler() = default;
        void Install();
        static void HandleSignal(int sig);
    };
}
