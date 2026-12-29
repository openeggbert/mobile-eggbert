# xna-cpp

A C++23 reimplementation of the small part of XNA 4.0 that [Mobile Eggbert](../README.md) uses,
built on SDL3. It is not a general XNA replacement: anything the game does not need is
deliberately absent.

The code is a reduced copy of CNA. It keeps the `Microsoft::Xna::Framework` and `CNA::` namespaces
and the header paths, so ported code compiles unchanged. The only renderer is `SDL_Renderer`.

## Contents

| Header | Provides |
|---|---|
| `Microsoft/Xna/Framework/*.hpp` | `Game`, `GameTime`, `GameWindow`, `GraphicsDeviceManager`, `TitleContainer`, `Color`, `Rectangle`, `Vector2`, `Vector3` |
| `Microsoft/Xna/Framework/Graphics/*.hpp` | `GraphicsDevice`, `SpriteBatch`, `Texture2D` and their enumerations |
| `Microsoft/Xna/Framework/Content/ContentManager.hpp` | Loading of PNG textures and WAV sounds |
| `Microsoft/Xna/Framework/Audio/*.hpp` | `SoundEffect`, `SoundEffectInstance` |
| `Microsoft/Xna/Framework/Input/*.hpp` | `Keyboard`, `Mouse`, `GamePad` (Back button only), `Touch/TouchPanel` |
| `Microsoft/Xna/Framework/GamerServices/Guide.hpp` | `Guide` without a trial mode and marketplace |
| `Microsoft/Devices/Sensors/*.hpp` | `Accelerometer` |
| `CNA/*.hpp` | `Logger`, target platform detection, `Platform/Entrypoint.hpp` |

A C# property `Name` is mapped to `getNameProperty()` / `setNameProperty()`.

## Behavior worth knowing

- The back buffer always has 800×480 pixels. It is scaled to the window as a whole, preserving the
  aspect ratio; mouse and touch positions are converted back to back buffer pixels.
- The game loop has a fixed time step. A key, click or touch shorter than one update is held until
  the next update has seen it.
- `SpriteBatch` draws immediately in call order. The sort mode and the layer depth are ignored.
- Without an audio device the game runs silently.
- On Emscripten `Game::Run()` blocks and needs Asyncify, which the CMake target enables.
- On Android the Back button is reported as the Back button of the first game pad, and saved
  games are stored in the internal storage of the application.

## Usage

[dotnet-cpp](../dotnet-cpp) is expected next to this directory; set `XNA_CPP_DOTNET_CPP_ROOT` to
use another location. SDL3 and SDL3_mixer are submodules of the Mobile Eggbert repository:

```bash
git submodule update --init
```

`--recursive` is not necessary: the nested submodules are audio decoders that are not used. Set
`XNA_CPP_USE_SYSTEM_SDL=ON` to use installed SDL3 (3.4 or newer) and SDL3_mixer instead.

```cmake
add_subdirectory(xna-cpp)
target_link_libraries(my_game PRIVATE XnaCpp::XnaCpp)
```

## Tests

```bash
cmake -S . -B build -G Ninja
cmake --build build --parallel 8
ctest --test-dir build --output-on-failure
```

## License

Ms-PL, see [LICENSE](LICENSE) and [NOTICE.md](NOTICE.md).
