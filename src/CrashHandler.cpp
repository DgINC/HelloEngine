#include "Engine/CrashHandler.hpp"
#include <csignal>
#include <iostream>
#include <cstdlib>
#include <fstream>

#ifdef _WIN32
  #include <windows.h>
#endif

namespace Engine {

void CrashHandler::Install() {
    std::signal(SIGSEGV, CrashHandler::HandleSignal);
    std::signal(SIGABRT, CrashHandler::HandleSignal);
}

void CrashHandler::HandleSignal(int sig) {
    std::cerr << "[CrashHandler] Caught signal: " << sig << "\n";
    // Write simple crash file
    std::ofstream out("crash_report.txt");
    out << "Signal: " << sig << std::endl;
    out.close();
    std::_Exit(1);
}

} // namespace Engine
