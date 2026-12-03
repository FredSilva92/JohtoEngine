# Phase 1 — Completion Checklist and Implementation Notes

## Goal

Complete the engine foundation before moving to Phase 2:

- Centralized logging
- Verified delta-time and input behavior
- Confirmed triangle rendering
- Clean separation of Core and Rendering responsibilities
- macOS verification and optional Windows verification
- Roadmap status update

## Phase 1 Checklist

- [ ] Add a centralized Core logger
- [ ] Replace direct engine logging output with logger calls
- [ ] Confirm Escape closes the window through `Input`
- [ ] Confirm delta time is measured and passed through the game loop
- [ ] Confirm a green triangle is visible
- [ ] Confirm OpenGL resources remain valid until shutdown
- [ ] Keep raw SDL calls in Core
- [ ] Keep raw OpenGL resource and draw operations in Rendering
- [ ] Complete macOS build and runtime verification
- [ ] Complete Windows build and runtime verification
- [ ] Mark Phase 1 as completed in the roadmap

## 1. Centralized Logger

Add these proposed files:

```text
Engine/Core/include/JohtoEngine/Core/Log.h
Engine/Core/src/Log.cpp
```

### `Log.h`

```cpp
#pragma once

#include <string>

namespace JohtoEngine::Core
{
    enum class LogLevel
    {
        Trace,
        Info,
        Warning,
        Error,
    };

    void Log(LogLevel level, const std::string& message);

#define LOG_TRACE(message) ::JohtoEngine::Core::Log(LogLevel::Trace, message)
#define LOG_INFO(message)  ::JohtoEngine::Core::Log(LogLevel::Info, message)
#define LOG_WARNING(message) ::JohtoEngine::Core::Log(LogLevel::Warning, message)
#define LOG_ERROR(message) ::JohtoEngine::Core::Log(LogLevel::Error, message)
}
```

### `Log.cpp`

```cpp
#include "JohtoEngine/Core/Log.h"

#include <iostream>

namespace JohtoEngine::Core
{
    void Log(LogLevel level, const std::string& message)
    {
        switch (level)
        {
            case LogLevel::Trace:
            case LogLevel::Info:
                std::cout << "[INFO] " << message << '\n';
                break;

            case LogLevel::Warning:
                std::cerr << "[WARNING] " << message << '\n';
                break;

            case LogLevel::Error:
                std::cerr << "[ERROR] " << message << '\n';
                break;
        }
    }
}
```

For this first implementation, the logger can print to `std::cout` or `std::cerr`. A later phase can add timestamps, filtering, files, and sinks.

### Update `Engine/Core/CMakeLists.txt`

```cmake
target_sources(johtoengine_core
    PRIVATE
        src/Engine.cpp
        src/Input.cpp
        src/Log.cpp
        src/Time.cpp
        src/Window.cpp
)
```

### Replace Engine diagnostics

Example initialization logging:

```cpp
if (SDL_Init(SDL_INIT_VIDEO) != 0)
{
    LOG_ERROR(std::string("Failed to initialize SDL: ") + SDL_GetError());
    return false;
}

LOG_INFO("SDL initialized.");

if (!gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress))
{
    LOG_ERROR("Failed to initialize GLAD.");
    return false;
}

LOG_INFO(std::string("OpenGL version: ") +
         reinterpret_cast<const char*>(glGetString(GL_VERSION)));
```

Window and shader setup diagnostics should use the same logging API or meaningful return values.

## 2. Use Delta Time

`Time::BeginFrame()` should run once at the beginning of the loop:

```cpp
while (!m_window.ShouldClose())
{
    m_time.BeginFrame();
    m_input.BeginFrame();

    m_window.PollEvents(m_input);

    if (m_input.IsKeyPressed(Key::Escape))
    {
        m_window.RequestClose();
    }

    const float deltaTime = m_time.GetDeltaSeconds();

    // Update game or engine state using deltaTime.

    m_renderer.setClearColor(0.05f, 0.05f, 0.08f, 1.0f);
    m_renderer.clear();
    m_renderer.Draw(m_triangleVertexArray, m_triangleShader, 3);

    m_window.SwapBuffers();
}
```

For a temporary test, an impractical delta time can be logged once during initialization or after a few frames:

```cpp
LOG_TRACE("Delta time: " + std::to_string(deltaTime));
```

Do not log delta time every frame in normal builds.

## 3. Verify Input

The existing input implementation should distinguish:

- `IsKeyDown()` — held during the current frame
- `IsKeyPressed()` — transitioned from released to pressed
- `IsKeyReleased()` — optional for future input support

The Escape test remains sufficient for Phase 1:

```cpp
if (m_input.IsKeyPressed(Key::Escape))
{
    m_window.RequestClose();
}
```

`A`, `D`, `W`, and `S` can be queried now, but movement is not required for Phase 1:

```cpp
if (m_input.IsKeyDown(Key::W))
{
    // Future movement code.
}
```

Space is not currently represented by `Key`. Add it only if Phase 1 testing requires it:

```cpp
enum class Key
{
    Escape,
    A,
    D,
    W,
    S,
    Space,
};
```

The input array size and window event mapping must then include the new key:

```cpp
case SDL_SCANCODE_SPACE:
    return Key::Space;
```

## 4. Verify Triangle Rendering

The required rendering setup is:

- `VertexArray` exists and is bound during setup
- `VertexBuffer` receives the three triangle positions
- Attribute `0` contains three `float` values
- `Triangle.vert` loads successfully
- `Triangle.frag` outputs green
- `Renderer::Draw()` calls `shader.Use()`, binds the vertex array, and calls `glDrawArrays()`

The frame loop should be conceptually equivalent to:

```cpp
m_renderer.setClearColor(0.05f, 0.05f, 0.08f, 1.0f);
m_renderer.clear();
m_renderer.Draw(m_triangleVertexArray, m_triangleShader, 3);
m_window.SwapBuffers();
```

Runtime checks:

1. The window opens.
2. The dark background is visible.
3. The green triangle is visible in the center.
4. Pressing Escape closes the window cleanly.

## 5. Resource Lifetime

OpenGL resources should be members of engine objects rather than created every frame:

```cpp
Rendering::Shader m_triangleShader;
Rendering::VertexArray m_triangleVertexArray;
Rendering::VertexBuffer m_triangleVertexBuffer;
```

The linked shader program must remain valid after individual vertex and fragment shader objects are deleted. The individual shader objects are deleted after linking, while `m_triangleShader` retains the shader program ID.

## 6. Responsibility Boundaries

### Core

Core may own:

- SDL initialization and event polling
- The OpenGL context lifecycle
- Window state
- Game loop
- Delta time
- Input abstraction
- Engine logging

Core should not be responsible for shader compilation or low-level mesh resource implementation.

### Rendering

Rendering may own:

- OpenGL resources
- Vertex arrays
- Vertex and index buffers
- Shader programs
- Clear and draw operations

Rendering should expose typed return values or failure states instead of depending on Core logging types.

## 7. Platform Verification

### macOS

```bash
cmake --preset unix-makefiles-debug
cmake --build --preset unix-makefiles-debug
```

Run the generated executable and verify initialization, input, and rendering.

### Windows

Use the existing Windows preset:

```bash
cmake --preset windows-vs
cmake --build --preset windows-vs --config Debug
```

Run the Debug executable and verify the same behavior.

## 8. Roadmap Update

Update the Phase 1 status in `docs/RoadMap.md`:

```markdown
Status:

* [ ] Planned
* [ ] In Progress
* [x] Completed
```

## Final Completion Definition

Phase 1 is complete when:

- The engine initializes and shuts down successfully
- Initialization failures produce meaningful logs
- Delta time is updated once per frame
- Escape closes the window through `Input`
- The green triangle renders successfully
- OpenGL resources remain valid until shutdown
- Raw SDL and OpenGL responsibilities remain separated
- macOS verification passes
- Windows verification passes or is explicitly tracked separately
- The roadmap and documentation reflect the completion state
