# Mobile Eggbert

Mobile Eggbert is a modified version of Speedy Blupi, originally developed for Windows Phone and released in 2013. The
project underwent the following transformations:

- decompiled by the ILSpy to the C# source code
- migrated from XNA 4.0 to Monogame
- migrated from C# to C++
- migrated from Monogame to CNA
- migrated from CNA to xna-cpp and dotnet-cpp

xna-cpp implements the part of XNA 4.0 the game uses on top of the SDL 3 (cross-platform software development library).
dotnet-cpp does the same for the .NET base class library.

The C++ source code was created using the following Git commit of the Git repository mobile-eggbert-core:

https://github.com/openeggbert/mobile-eggbert-core/commit/1cbc13415b768085b7f5c97fbf35a773d7f14a8e

## Development

### Dependencies

Both libraries are part of this repository, in [xna-cpp](xna-cpp/README.md) and
[dotnet-cpp](dotnet-cpp/README.md). SDL3 and SDL3_mixer are submodules in `xna-cpp/third_party/`;
initialise them after cloning:

```bash
git submodule update --init
```

`--recursive` is not necessary: the nested submodules are audio decoders the game does not use.

### Build presets

The game renders with SDL_Renderer on every platform. `CMakePresets.json` provides one preset per
target, each with its own build directory `build/<preset>/`:

| Target | Preset | Requirements |
|---|---|---|
| Linux | `linux-sdl-renderer` | |
| macOS | `macos-sdl-renderer` | shown only on a macOS host |
| Web | `web-sdl-renderer` | activated Emscripten SDK with `EMSDK` set |
| Windows / Wine | `windows-sdl-renderer` | MinGW-w64 cross-toolchain (e.g., `sudo apt install mingw-w64`) |

```bash
cmake --preset linux-sdl-renderer
cmake --build --preset linux-sdl-renderer --parallel 4
```

The presets need Ninja and ccache. Linux, macOS and Windows presets use Debug; the web preset uses
Release. Native builds copy `Content/` and `worlds/` beside the executable; web builds embed their
assets in `WindowsPhoneSpeedyBlupi.data`.

For Android see [ANDROID.md](ANDROID.md).

### Windows native build

```powershell
cmake -S . -B build-windows
cmake --build build-windows --target WindowsPhoneSpeedyBlupi
```

### Web / Emscripten build

#### Prerequisites

1. Install and activate the [Emscripten SDK](https://emscripten.org/docs/getting_started/downloads.html):
   ```bash
   git clone https://github.com/emscripten-core/emsdk.git
   cd emsdk
   ./emsdk install latest
   ./emsdk activate latest
   source ./emsdk_env.sh
   ```
2. Ensure the submodules are initialised:
   ```bash
   git submodule update --init
   ```

#### Configure

```bash
source /path/to/emsdk/emsdk_env.sh
cmake --preset web-sdl-renderer
```

#### Build

```bash
cmake --build --preset web-sdl-renderer --parallel 4
```

#### Run

```bash
emrun build/web-sdl-renderer/WindowsPhoneSpeedyBlupi.html
```

#### Generated files

| File | Description |
|------|-------------|
| `WindowsPhoneSpeedyBlupi.html` | Main entry point — open in browser |
| `WindowsPhoneSpeedyBlupi.js`   | Emscripten JS glue |
| `WindowsPhoneSpeedyBlupi.wasm` | WebAssembly binary |
| `WindowsPhoneSpeedyBlupi.data` | Preloaded asset bundle |

#### Virtual filesystem layout

| Path | Source directory | Notes |
|------|-----------------|-------|
| `/Content/backgrounds` | `Content/backgrounds/` | Read-only; preloaded |
| `/Content/icons` | `Content/icons/` | Read-only; preloaded |
| `/Content/sounds` | `Content/sounds/` | Read-only; preloaded |
| `/worlds` | `worlds/` | Read-only; preloaded |
| `/save` | IndexedDB (IDBFS) | Writable; persists `SpeedyBlupi` save file |

#### Notes

- Save data (`SpeedyBlupi`) is stored in `/save/.cna_isolated_storage/SpeedyBlupi`
  backed by the browser's IndexedDB. It is flushed to IndexedDB on every write
  and on page unload.
- Audio uses SDL_mixer; the browser may require a user gesture before audio
  starts. If no sound is heard, click the canvas once.
- CPU usage is bounded — xna-cpp's blocking `Game::Run()` yields to
  `requestAnimationFrame` through Asyncify between frames.
- **Game speed**: the Web build uses a fixed-timestep accumulator in
  xna-cpp's game loop to match native desktop timing. The browser calls the RAF
  callback at ~60 Hz; real inter-frame wall-clock time is measured and
  accumulated, and `Update()` fires only when one full `TargetElapsedTime`
  slice has accumulated. This ensures gameplay speed is identical to
  Linux/Windows regardless of the browser's actual RAF cadence. A 500 ms
  spike cap prevents runaway catch-up after the tab is backgrounded.

## Progress
