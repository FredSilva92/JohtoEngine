# Phase 1 — Foundation Implementation Guide

This document describes how to complete Phase 1 of JohtoEngine:

- Delta Time
- Input handling
- Triangle rendering
- Logging

The implementation should preserve the separation between Core and Rendering: Core owns SDL, the game loop, time, input, and logging, while Rendering owns OpenGL resources and draw operations.

---

## 1. Delta Time

Add a small `Time` class in `Engine/Core`, or keep timing state in `Engine` for the initial implementation. A separate class is preferable because it has a clear responsibility.

### Proposed files

```text
Engine/Core/include/JohtoEngine/Core/Time.h
Engine/Core/src/Time.cpp
```

### `Time.h`

```cpp
#pragma once

namespace JohtoEngine::Core
{
    class Time
    {
    public:
        void BeginFrame();

        float GetDeltaSeconds() const;

    private:
        unsigned long long m_previousTick = 0;
        float m_deltaSeconds = 0.0f;
    };
}
```

### `Time.cpp`

```cpp
#include "JohtoEngine/Core/Time.h"

#include <SDL.h>

namespace JohtoEngine::Core
{
    void Time::BeginFrame()
    {
        const unsigned long long currentTick = SDL_GetTicks64();

        if (m_previousTick == 0)
        {
            m_previousTick = currentTick;
            m_deltaSeconds = 0.0f;
            return;
        }

        m_deltaSeconds = static_cast<float>(currentTick - m_previousTick) / 1000.0f;
        m_previousTick = currentTick;
    }

    float Time::GetDeltaSeconds() const
    {
        return m_deltaSeconds;
    }
}
```

### Game loop usage

```cpp
while (!m_window.ShouldClose())
{
    m_time.BeginFrame();

    m_window.PollEvents();

    const float deltaTime = m_time.GetDeltaSeconds();

    // Update(deltaTime);

    m_renderer.clear();
    m_window.SwapBuffers();
}
```

Add `Time m_time;` to `Engine`.

Using the first frame as an initialization frame avoids an artificial large delta time.

Add `src/Time.cpp` to `Engine/Core/CMakeLists.txt`:

```cmake
target_sources(johtoengine_core
    PRIVATE
        src/Engine.cpp
        src/Window.cpp
        src/Time.cpp
)
```

---

## 2. Input Handling

For this phase, create a small polling-based `Input` class. SDL owns the platform events, but the rest of the engine should not need to use SDL event types directly.

### Proposed files

```text
Engine/Core/include/JohtoEngine/Core/Input.h
Engine/Core/src/Input.cpp
```

```cpp
#pragma once

namespace JohtoEngine::Core
{
    enum class Key
    {
        Escape,
        A,
        D,
        W,
        S,
    };

    class Input
    {
    public:
        void BeginFrame();
        void SetKeyState(Key key, bool pressed);

        bool IsKeyPressed(Key key) const;
        bool IsKeyDown(Key key) const;

    private:
        bool m_currentState[5] = {};
        bool m_previousState[5] = {};

        static int GetKeyIndex(Key key);
    };
}
```

A more complete implementation can use `SDL_SCANCODE` constants as its internal state, but a small key enum is useful for the first foundation phase.

Recommended behavior:

- `BeginFrame()` copies the current state into the previous state.
- `SetKeyState()` updates the current state.
- `IsKeyDown()` checks whether a key is currently pressed.
- `IsKeyPressed()` checks whether a key changed from released to pressed during the frame.

### SDL event integration

`Window::PollEvents()` should collect SDL keyboard events and update `Input`:

```cpp
case SDL_KEYDOWN:
    if (event.key.repeat == 0)
    {
        // input.SetKeyState(Key::Escape, true);
    }
    break;

case SDL_KEYUP:
    // input.SetKeyState(Key::Escape, false);
    break;
```

One clean design is for `Window` to expose a callback or reference to `Input`:

```cpp
void PollEvents(Input& input);
```

Example handling for Escape:

```cpp
if (event.key.keysym.scancode == SDL_SCANCODE_ESCAPE)
{
    input.SetKeyState(Key::Escape, event.type == SDL_KEYDOWN);
}
```

Alternatively, implement an internal key-state update using `SDL_GetKeyboardState()` once per frame. Event-based handling is still useful for close requests.

### Game loop usage

```cpp
m_input.BeginFrame();
m_window.PollEvents(m_input);

if (m_input.IsKeyPressed(Key::Escape))
{
    m_window.RequestClose();
}
```

Add `Input m_input;` to `Engine`.

Add `src/Input.cpp` to `Engine/Core/CMakeLists.txt`.

---

## 3. Triangle Rendering

The existing GPU resource classes can support a triangle.

Required resources:

- `VertexArray`
- `VertexBuffer`
- `Shader`
- `Triangle.vert`
- `Triangle.frag`

### 3.1 Create a vertex layout

```cpp
const float triangleVertices[] = {
     0.0f,  0.5f, 0.0f,
    -0.5f, -0.5f, 0.0f,
     0.5f, -0.5f, 0.0f,
};
```

These values use Normalized Device Coordinates. No MVP matrix is required during Phase 1.

### 3.2 Configure OpenGL attributes

After binding the vertex array and creating the vertex buffer:

```cpp
m_vertexArray.Bind();
m_vertexBuffer.Bind();

glEnableVertexAttribArray(0);
glVertexAttribPointer(
    0,
    3,
    GL_FLOAT,
    GL_FALSE,
    3 * sizeof(float),
    nullptr);

VertexArray::Unbind();
VertexBuffer::Unbind();
```

OpenGL calls should remain in the Rendering module. Prefer adding methods to `VertexArray`, `VertexBuffer`, or a new mesh/geometry class instead of placing raw attribute setup in `Engine.cpp`.

### 3.3 Load the shaders

Add shader members to `Engine` for the initial implementation:

```cpp
#include "JohtoEngine/Rendering/Shader.h"
#include "JohtoEngine/Rendering/VertexArray.h"
#include "JohtoEngine/Rendering/VertexBuffer.h"
```

During initialization:

```cpp
if (!m_shader.Load(
        "Assets/Shaders/Triangle.vert",
        "Assets/Shaders/Triangle.frag"))
{
    return false;
}
```

A robust implementation should not rely on the process working directory. Resolve assets relative to the executable or use a project asset-root configuration.

### 3.4 Draw the triangle

Add an implementation to `Renderer`:

```cpp
void Renderer::Draw(const VertexArray& vertexArray,
                    const Shader& shader,
                    GLsizei vertexCount)
{
    shader.Use();
    vertexArray.Bind();
    glDrawArrays(GL_TRIANGLES, 0, vertexCount);
    VertexArray::Unbind();
}
```

The header will need the relevant forward declarations or includes:

```cpp
namespace JohtoEngine::Rendering
{
    class Shader;
    class VertexArray;

    class Renderer
    {
    public:
        void Draw(const VertexArray& vertexArray,
                  const Shader& shader,
                  GLsizei vertexCount);
    };
}
```

In the engine loop:

```cpp
m_renderer.setClearColor(0.05f, 0.05f, 0.08f, 1.0f);
m_renderer.clear();
m_renderer.Draw(m_triangleVertexArray, m_shader, 3);

m_window.SwapBuffers();
```

### Suggested lifetime

Use RAII members in `Engine`:

```cpp
Rendering::Shader m_shader;
Rendering::VertexArray m_triangleVertexArray;
Rendering::VertexBuffer m_triangleVertexBuffer;
```

Constructing `VertexBuffer` from the triangle array is already supported:

```cpp
m_triangleVertexBuffer.SetData(
    triangleVertices,
    sizeof(triangleVertices));
```

Avoid allocating or deleting OpenGL resources every frame.

---

## 4. Logging

Replace direct `std::cout` and `std::cerr` usage outside temporary diagnostics with a centralized logger.

### Proposed files

```text
Engine/Core/include/JohtoEngine/Core/Log.h
Engine/Core/src/Log.cpp
```

### Log levels

```cpp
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

    #define LOG_TRACE(message) JohtoEngine::Core::Log(LogLevel::Trace, message)
    #define LOG_INFO(message)  JohtoEngine::Core::Log(LogLevel::Info, message)
    #define LOG_WARNING(message) JohtoEngine::Core::Log(LogLevel::Warning, message)
    #define LOG_ERROR(message) JohtoEngine::Core::Log(LogLevel::Error, message)
}
```

For the first implementation, write colored or plain messages to `std::cout` and `std::cerr`. Later, the logger can add timestamps, file sinks, multiple outputs, and configuration.

### Initialization logging

```cpp
LOG_INFO("Initializing SDL.");

if (SDL_Init(SDL_INIT_VIDEO) != 0)
{
    LOG_ERROR(SDL_GetError());
    return false;
}

LOG_INFO("OpenGL renderer initialized.");
LOG_INFO("OpenGL version: " + std::string(
    reinterpret_cast<const char*>(glGetString(GL_VERSION))));
```

### Coding rules

- Use `LOG_INFO` for successful initialization milestones.
- Use `LOG_WARNING` for recoverable problems.
- Use `LOG_ERROR` for failures that prevent an operation from completing.
- Do not log normal expected values every frame unless explicitly debugging.
- Keep macros or logger calls at use sites, but keep formatting and output behavior in `Log.cpp`.
- Do not use assertions for recoverable file-loading or initialization failures.

### Shader logging

The existing `Shader` implementation already prints compilation and linking failures. It should eventually call the engine logging API instead of using `std::cerr` directly.

A cycle must be avoided:

```text
Core depends on Rendering
Rendering should not depend on Core
```

Therefore, the initial centralized logger can remain in Core, while Rendering should expose failures through return values or callback interfaces. A later phase can move logging to a shared infrastructure module that neither Core nor Rendering owns.

---

## CMake Updates

Add the new source files:

```cmake
target_sources(johtoengine_core
    PRIVATE
        src/Engine.cpp
        src/Input.cpp
        src/Time.cpp
        src/Window.cpp
        src/Log.cpp
)
```

Each public header should live under `Engine/Core/include/JohtoEngine/Core`.

---

## Recommended Implementation Order

1. Add `Log` and replace direct standard-stream output.
2. Add `Time` and calculate `DeltaTime`.
3. Add `Input` and process SDL keyboard events.
4. Create the triangle vertex array and vertex buffer.
5. Load `Triangle.vert` and `Triangle.frag` during initialization.
6. Draw the triangle through `Renderer::Draw()`.
7. Build and run on macOS, then add Windows verification.

## Completion Criteria

Phase 1 should be considered complete when:

- Initialization failures produce meaningful engine log messages.
- Delta time is measured in seconds and updated once per frame.
- Escape or another test key can close the window through the Input abstraction.
- The triangle shader files are loaded successfully.
- A green triangle is visible on screen.
- OpenGL resources remain valid until shutdown.
- Raw SDL and OpenGL calls are confined to Platform/Core and Rendering respectively.
