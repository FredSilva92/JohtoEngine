# JohtoEngine

Minimal C++ project scaffolded with CMake, SDL2, GLAD, and GLM.

## Prerequisites

Set `VCPKG_ROOT` to your vcpkg installation path.

## Build

```bash
cmake --preset windows-vs-vcpkg
cmake --build --preset windows-vs-vcpkg --config Debug
```

## Run

```bash
build/windows-vs-vcpkg/bin/Debug/johtoengine.exe
```

On Windows with Visual Studio presets, binaries are generated under `build/windows-vs-vcpkg/bin/Debug` or `build/windows-vs-vcpkg/bin/Release`.
