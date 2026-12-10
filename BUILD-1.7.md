# Building for Skyrim SE/AE 1.7.x

Skyrim 1.7.x (e.g. 1.7.104) uses a new Address Library v5 format. Rebuilding **Glow Be Gone SKSE Updated**
against **CommonLibSSE-NG 13.1.0** adds native 1.7.x (SKSE 2.3.x) compatibility.

Changes on this branch:

- `CMakeLists.txt`: optional `GBG_COMMONLIB_ROOT` and `GBG_DKUTIL_ROOT` for out-of-tree / cross
  builds without requiring PowerShell (`!Update.ps1`), keeping the default Windows/vcpkg flow
  unchanged when unset.
- `cmake/Plugin.h.in` & `src/main.cpp`: move `SKSEPlugin_Version`/`SKSEPlugin_Query` out of the
  precompiled header into `src/main.cpp`, update to CommonLibSSE-NG 13.1 API (`UsesAddressLibrary()`,
  `UsesNoStructs()`), replace removed `SKSEAPI` macro with `__cdecl`, and pass `false` to
  `SKSE::Init(a_skse, false)` so DKUtil's logger stays intact.
- `src/Hooks.h`, `src/Hooks.cpp`, `src/Events.cpp`, `src/Config.cpp`: update `ForEachContainerObject`
  visitor return type to `RE::BSContainer::ForEachResult`, use static `Hook_LoadBuffer` vfunc hooks,
  use `std::function<void()>` lambdas with `SKSE::GetTaskInterface()->AddTask`, and instantiate
  `DKUtil::Config::detail::AData` templates cleanly.
- `cmake/cross/directxtkConfig.cmake`: header-only stand-in for `Microsoft::DirectXTK`.

## Cross-compiling on macOS/Linux (clang-cl + xwin), as used for the release DLL

```bash
TC=$PWD/CommonLibSSE-NG/cmake/toolchain-linux-clangcl.cmake
cmake -S GlowBeGoneSSE -B gbg-build -G Ninja -DCMAKE_BUILD_TYPE=Release \
      -DCMAKE_TOOLCHAIN_FILE=$TC -DXWIN_SYSROOT=$PWD/xwin-out \
      -DCMAKE_MSVC_RUNTIME_LIBRARY=MultiThreadedDLL \
      -DBUILD_TESTS=OFF -DENABLE_SKYRIM_VR=OFF \
      -DSKSEPluginAuthor=gottyduke \
      -DGBG_COMMONLIB_ROOT=$PWD/CommonLibSSE-NG \
      -DGBG_DKUTIL_ROOT=$PWD/DKUtil \
      -Dspdlog_DIR=$PWD/deps-install/lib/cmake/spdlog \
      -Ddirectxtk_DIR=$PWD/GlowBeGoneSSE/cmake/cross \
      -DDIRECTXTK_INCLUDE_DIR=$PWD/DirectXTK/Inc \
      -DRAPIDCSV_INCLUDE_DIRS=$PWD/rapidcsv/src \
      "-DCMAKE_CXX_FLAGS=-I$PWD/xbyak -I$PWD/json/include -I$PWD/tomlplusplus/include -I$PWD/simpleini"
cmake --build gbg-build
# -> gbg-build/GlowBeGoneSSE.dll
```

Tested live on Skyrim 1.7.104 with SKSE 2.3.1: loads (`loaded correctly`), installs `Character` and
`PlayerCharacter` `LoadGame` hooks, and registers event sinks cleanly.
