# Windows Build Notes

## Building with MinGW (CLion default toolchain)

The project is configured to build on Windows using the bundled CLion MinGW
toolchain (GCC/G++ targeting `x86_64-w64-mingw32`).

### Running the executable outside CLion

When built with MinGW the executable normally depends on MinGW runtime DLLs that
are only available inside the CLion/MSYS2 environment:

| DLL | Handled by |
|-----|-----------|
| `libgcc_s_seh-1.dll` | Copied next to the executable at build time |
| `libstdc++-6.dll` | Copied next to the executable at build time |
| `libwinpthread-1.dll` | Copied next to the executable at build time, if the toolchain has it |
| `SDL3.dll` | Copied next to the executable at build time |

SDL_mixer is linked statically.

After a successful build the output directory
(`cmake-build-debug/` or your chosen build dir) should contain:

```
WindowsPhoneSpeedyBlupi.exe
libgcc_s_seh-1.dll
libstdc++-6.dll
libwinpthread-1.dll
SDL3.dll
Content/   (game assets)
worlds/    (game levels)
```

You can copy this entire directory to any Windows machine and run the game
without installing MinGW, CLion, or any other runtime.

### How it is implemented (CMake)

`CMakeLists.txt` locates the MinGW runtime DLLs with `g++ -print-file-name=<dll>` at configure
time. A `POST_BUILD` command copies them, together with the DLLs reported by
`$<TARGET_RUNTIME_DLLS>`, next to the executable (see `cmake/CopyRuntimeDlls.cmake`).

### Linux / Web / Android

These changes are fully guarded by `if(MINGW)` / `if(WIN32)` and have no effect
on Linux, Emscripten (WebAssembly), or Android builds.
