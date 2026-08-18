# JohtoEngine

JohtoEngine is being organized as a reusable engine library plus a separate Sandbox executable.

## Build

```bash
cmake --preset windows-vs
cmake --build --preset windows-vs --config Debug
```

## Run

```bash
build/windows-vs/bin/Debug/johtoengine.exe
```

The engine code now lives under `Engine/Core`, while the runnable application lives under `Sandbox`.
