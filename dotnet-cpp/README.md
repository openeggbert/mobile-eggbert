# dotnet-cpp

A C++23 reimplementation of the small part of the .NET base class library that
[Mobile Eggbert](../README.md) uses. It is not a general .NET runtime: anything the game (or
[xna-cpp](../xna-cpp)) does not need is deliberately absent.

The code is a reduced copy of sharp-runtime, and it keeps that project's `System::` and
`SharpRuntime::` namespaces and header paths, so ported code compiles unchanged.

## Contents

| Header | Provides |
|---|---|
| `System/*.hpp` | `Object`, `EventArgs`, `EventHandler<T>`, `Math`, `Random`, `String`, `TimeSpan`, exceptions |
| `System/IO/*.hpp` | `Stream`, `FileStream`, `MemoryStream`, `StreamReader`, `FileMode` |
| `System/IO/IsolatedStorage/*.hpp` | `IsolatedStorageFile`, `IsolatedStorageFileStream` |
| `System/Text/*.hpp` | `Encoding` (UTF-8), `StringBuilder` |
| `SharpRuntime/SharpRuntimeHelper.hpp` | C# primitive type aliases (`intcs`, `bytecs`, …) |
| `SharpRuntime/Prop.hpp` | `DDATA` / `IDATA` property macros |
| `SharpRuntime/Storage/StoragePaths.hpp` | Location of the isolated storage |

A C# property `Name` is mapped to `getNameProperty()` / `setNameProperty()`.

Isolated storage lives in `.cna_isolated_storage` in the working directory, and in
`/save/.cna_isolated_storage` on Emscripten. Android has no writable working directory, so the
platform layer has to call `StoragePaths::SetIsolatedStorageRootOverride()`; xna-cpp does.

## Usage

```cmake
add_subdirectory(dotnet-cpp)
target_link_libraries(my_game PRIVATE DotNetCpp::DotNetCpp)
```

## Tests

```bash
cmake -S . -B build -G Ninja
cmake --build build --parallel 8
ctest --test-dir build --output-on-failure
```

## License

MIT, see [LICENSE](LICENSE).
