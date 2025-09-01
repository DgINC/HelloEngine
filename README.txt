HelloEngine - minimal skeleton assembled by ChatGPT.

Structure:
- include/Engine: public headers (Module, ModuleManager, HotReloadManager, Export, PluginAPI, CrashHandler, Core)
- src: engine implementation (main, Core, ModuleManager, HotReloadManager, CrashHandler)
- plugins: example plugins (GameLogic, Physics, AI)

Build (Linux/macOS/WSL):
  mkdir build && cd build
  cmake ..
  cmake --build .

After build the executable HelloEngine will be created. Plugins will be built and copied into
the executable directory's plugins/ folder (CMake custom command).

Notes:
- Modify any plugin and rebuild just that target to simulate hot reload (the engine polls timestamps).
- Crash handling is minimal and only logs a file; integrate Crashpad/Breakpad for real projects.
