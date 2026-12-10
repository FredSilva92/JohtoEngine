# Phase 2 — Camera, Transform, and MVP Implementation Plan

## Goal

Complete the remaining Phase 2 rendering work by adding reusable transformations, a perspective camera, and model-view-projection matrix support to the existing OpenGL renderer.

## Current State

The project already has:

- Vertex buffers, index buffers, and vertex arrays
- Shader loading, compilation, linking, validation, and uniform setters
- Indexed drawing through `Renderer::DrawIndexed()`
- An SDL window with viewport and window-size handling
- A reusable `Transform`
- A reusable `Camera`
- Model, view, and projection matrix integration
- Camera aspect-ratio updates
- An indexed rectangular MVP demo
- GLM linked into the Rendering module

Still to validate or finish:

- Confirm reliable Escape-key shutdown
- Confirm resizing remains visually stable
- Confirm transform translation and rotation are visually correct
- Confirm no OpenGL draw or resource errors
- Update the completion checkboxes and roadmap status

Depth testing and cube geometry are optional follow-ups. They are not required to complete the rectangle MVP demo.

## Scope

Implement only:

1. `Transform`
2. `Camera`
3. MVP matrix support
4. Integration with `Engine`
5. A small indexed rectangular or cubic demo

Do not implement scenes, ECS, resource management, or mesh ownership in this phase unless it is needed for an immediate rendering abstraction.

## Completion Criteria

Phase 2 is complete when:

- [x] A `Transform` produces a model matrix.
- [x] A `Camera` produces view and perspective projection matrices.
- [x] The window size changes update the viewport and camera aspect ratio.
- [x] The vertex shader accepts an MVP matrix uniform.
- [x] `Renderer` or the engine demo passes the MVP matrix to `Shader`.
- [x] A transformable indexed rectangle or cube renders correctly.
- [ ] Translation and rotation are visibly correct.
- [ ] The project builds successfully on macOS.
- [ ] `docs/RoadMap.md` marks Phase 2 as complete.

---

# 1. Define Matrix and Angle Conventions

Use GLM and store public-facing rotations in radians.

Recommended conventions:

- Column-major matrices, matching GLM
- OpenGL clip-space convention
- Y-up coordinate system
- Right-handed coordinate system
- Radians for public and internal APIs
- Right-multiplication for model transforms
- MVP multiplication order: `projection * view * model`

Use Euler angles only if a small explicit API is needed for the first implementation:

```cpp
glm::vec3 m_position;
glm::vec3 m_rotation;
glm::vec3 m_scale;
```

Prefer quaternions in a later revision if Euler-angle coupling causes problems.

Do not mix degrees and radians silently.

---

# 2. Implement `Transform`

## Files

Create:

```text
Engine/Rendering/include/JohtoEngine/Rendering/Transform.h
Engine/Rendering/src/Transform.cpp
```

Update:

```text
Engine/Rendering/CMakeLists.txt
```

## Suggested API

```cpp
class Transform
{
public:
    Transform();

    void SetPosition(const glm::vec3& position);
    void SetRotation(const glm::vec3& rotationRadians);
    void SetScale(const glm::vec3& scale);

    void Translate(const glm::vec3& delta);
    void Rotate(const glm::vec3& deltaRadians);

    const glm::vec3& GetPosition() const;
    const glm::vec3& GetRotation() const;
    const glm::vec3& GetScale() const;

    glm::mat4 GetModelMatrix() const;

private:
    glm::vec3 m_position;
    glm::vec3 m_rotation;
    glm::vec3 m_scale;
};
```

## Implementation Details

Build the matrix in a predictable order:

```cpp
glm::mat4 model(1.0f);
model = glm::translate(model, m_position);
model = glm::rotate(model, m_rotation.x, glm::vec3(1.0f, 0.0f, 0.0f));
model = glm::rotate(model, m_rotation.y, glm::vec3(0.0f, 1.0f, 0.0f));
model = glm::rotate(model, m_rotation.z, glm::vec3(0.0f, 0.0f, 1.0f));
model = glm::scale(model, m_scale);
```

Initialize:

- Position to `(0, 0, 0)`
- Rotation to `(0, 0, 0)` radians
- Scale to `(1, 1, 1)`

Add a constructor with optional initial values only if it improves the demo API.

## Validation

Test the matrix as follows:

- No transform returns identity.
- Translation changes the fourth matrix column.
- Uniform scale changes object size.
- Rotation changes visible vertices and axes.
- Combining translate, rotate, and scale uses the intended order.

---

# 3. Implement `Camera`

## Files

Create:

```text
Engine/Rendering/include/JohtoEngine/Rendering/Camera.h
Engine/Rendering/src/Camera.cpp
```

Update:

```text
Engine/Rendering/CMakeLists.txt
Engine/Core/include/JohtoEngine/Core/Engine.h
Engine/Core/src/Engine.cpp
Engine/Core/src/Window.cpp
```

## Suggested API

```cpp
class Camera
{
public:
    Camera(float fieldOfViewRadians,
           float aspectRatio,
           float nearClip,
           float farClip);

    void SetPosition(const glm::vec3& position);
    void SetRotation(const glm::vec3& rotationRadians);
    void SetFieldOfView(float fieldOfViewRadians);
    void SetAspectRatio(float aspectRatio);
    void SetClipPlanes(float nearClip, float farClip);

    glm::mat4 GetViewMatrix() const;
    glm::mat4 GetProjectionMatrix() const;

private:
    glm::vec3 m_position;
    glm::vec3 m_rotation;
    float m_fieldOfView;
    float m_aspectRatio;
    float m_nearClip;
    float m_farClip;
};
```

## Initial Implementation

Use look-at based on Euler-facing orientation or a direct first implementation:

```cpp
const glm::vec3 target = m_position + glm::vec3(0.0f, 0.0f, -1.0f);
const glm::mat4 view = glm::lookAt(m_position, target, glm::vec3(0.0f, 1.0f, 0.0f));
```

For the first demo, a fixed camera position such as `(0, 0, 3)` and a target of `(0, 0, 0)` is sufficient.

Build the perspective matrix with:

```cpp
const glm::mat4 projection = glm::perspective(
    m_fieldOfView,
    m_aspectRatio,
    m_nearClip,
    m_farClip);
```

Use explicit aspect ratio in radians for a convention that remains obvious.

## Camera Orientation

For this initial implementation, add only:

- Position
- Rotation or a fixed forward direction
- View matrix
- Perspective projection

Avoid adding first-person movement, mouse look, or camera input until `Camera` is stable. Those features belong to input integration rather than matrix fundamentals.

## Window Resizing

Expose window dimensions safely rather than storing them in `Renderer` only.

Recommended options:

- `Window::GetWidth()` and `Window::GetHeight()`
- A size query function that returns an SDL size
- A size-changed callback

Update both in `Engine::Run()` or `Window::PollEvents()`:

```cpp
camera.SetAspectRatio(static_cast<float>(width) / static_cast<float>(height));
m_renderer.setViewport(0, 0, width, height);
```

Guard against a zero height when calculating aspect ratio.

---

# 4. Add MVP Matrix Support

## Shader Update

Update `Assets/Shaders/Triangle.vert` to accept an MVP uniform:

```glsl
#version 410 core

layout(location = 0) in vec3 a_Position;

uniform mat4 u_MVP;

void main()
{
    gl_Position = u_MVP * vec4(a_Position, 1.0);
}
```

Keep `Triangle.frag` unchanged for the initial demo unless vertex colors are added.

## Engine Integration

Add demo state to `Engine.h`:

```cpp
#include "JohtoEngine/Rendering/Camera.h"
#include "JohtoEngine/Rendering/Transform.h"

Rendering::Camera m_camera;
Rendering::Transform m_transform;
```

The initial implementation can construct the camera in `Engine::Initialize()` or as a member initialized with valid defaults.

Every frame:

```cpp
const glm::mat4 model = m_transform.GetModelMatrix();
const glm::mat4 view = m_camera.GetViewMatrix();
const glm::mat4 projection = m_camera.GetProjectionMatrix();
const glm::mat4 mvp = projection * view * model;

m_triangleShader.Use();
m_triangleShader.SetUniform("u_MVP", mvp);
```

Let `Renderer` remain responsible for binding and draw calls:

```cpp
m_renderer.DrawIndexed(
    m_triangleVertexArray,
    m_triangleIndexBuffer,
    m_triangleShader);
```

Do not add MVP logic to `VertexArray` or `VertexBuffer`.

## Uniform Responsibility

Keep MVP ownership in the engine/demo for now:

- `Transform` builds model
- `Camera` builds view and projection
- `Engine` or a future scene/mesh renderer builds and submits MVP
- `Shader` uploads the matrix
- `Renderer` submits draw geometry

This separation avoids premature resource or scene abstractions.

---

# 5. Replace the Hard-Coded Triangle

Choose one minimal demo:

## Recommended First Demo: Indexed Rectangle

Vertices:

```cpp
const float rectangleVertices[] = {
    -0.5f, -0.5f, 0.0f,
     0.5f, -0.5f, 0.0f,
     0.5f,  0.5f, 0.0f,
    -0.5f,  0.5f, 0.0f,
};

const unsigned int rectangleIndices[] = {
    0, 1, 2,
    2, 3, 0,
};
```

Then set:

```cpp
m_transform.SetPosition(glm::vec3(0.0f, 0.0f, -1.0f));
m_transform.SetScale(glm::vec3(1.0f, 1.0f, 1.0f));
```

This is enough to validate:

- Vertex array layout
- Vertex buffer
- Index buffer
- Shader uniform
- Transform matrix
- Camera matrix

## Optional Follow-Up: Indexed Cube

After rectangle rendering is stable, optionally extend the demo to a cube.

Use:

- 24 vertices or 8 vertices with an index list
- 36 indices
- Depth testing
- `GL_DEPTH_TEST`
- A clear mask containing both color and depth

Do not add face colors or textures in this phase.

Enable depth testing once cube geometry is used:

```cpp
glEnable(GL_DEPTH_TEST);
```

Clear depth each frame:

```cpp
glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
```

---

# 6. Implementation Order

## Step 1 — Transform

- [x] Create `Transform.h`
- [x] Create `Transform.cpp`
- [x] Add both files to `Engine/Rendering/CMakeLists.txt`
- [x] Implement position, rotation, scale, and model matrix
- [x] Build the project

## Step 2 — Camera

- [x] Create `Camera.h`
- [x] Create `Camera.cpp`
- [x] Add both files to `Engine/Rendering/CMakeLists.txt`
- [x] Implement position, field of view, aspect ratio, near/far clip, view, and projection
- [x] Build the project

## Step 3 — Window Resizing

- [x] Add width and height query support to `Window`
- [x] Update the OpenGL viewport on resize
- [x] Update camera aspect ratio on resize
- [x] Guard against invalid dimensions
- [ ] Verify resize behavior at runtime

## Step 4 — Shader MVP Uniform

- [x] Add `u_MVP` to `Triangle.vert`
- [x] Rebuild the shader loading path or confirm the asset copy path
- [x] Confirm `Shader::SetUniform("u_MVP", mvp)` resolves the uniform
- [x] Build the project

## Step 5 — Engine Integration

- [x] Include `Transform` and `Camera` in `Engine.h`
- [x] Add camera and transform members
- [x] Initialize camera state in `Engine::Initialize()`
- [x] Set a demo transform
- [x] Compute and upload MVP every frame
- [x] Draw the indexed rectangle or cube

## Step 6 — Runtime Validation

- [x] Build with `unix-makefiles-debug`
- [ ] Run the engine executable
- [ ] Confirm the indexed rectangle is visible
- [ ] Resize the window and confirm aspect ratio is stable
- [ ] Confirm continuous rotation is visible
- [ ] Confirm transform translation produces visible movement
- [ ] Confirm no OpenGL draw or resource errors
- [ ] Test window close and engine shutdown
- [ ] Rebuild from a clean preset

# 7. Remaining Work Plan

## 7.1 Stabilize Window Shutdown

Update `Engine::Run()` so Escape closes the window using the held-key state:

```cpp
if (m_input.IsKeyDown(Key::Escape))
{
    m_window.RequestClose();
}
```

Also verify:

- SDL `SDL_QUIT` events set `m_shouldClose`
- Repeated Escape keydown events do not cause duplicate state changes
- Window destruction and `SDL_Quit()` complete without leaks

## 7.2 Verify Window Resize Behavior

Keep viewport and camera aspect-ratio updates in `Engine::Run()` behind valid-size guards:

```cpp
if (windowWidth > 0 && windowHeight > 0)
{
    m_camera.SetAspectRatio(
        static_cast<float>(windowWidth) /
        static_cast<float>(windowHeight));
    m_renderer.setViewport(0, 0, windowWidth, windowHeight);
}
```

Then manually test:

- Resize from 1280 x 720 to a wider window
- Resize to a taller window
- Resize to the minimum supported dimensions
- Confirm the rectangle remains proportionally undistorted
- Confirm no invalid aspect ratio or viewport call occurs at zero dimensions

## 7.3 Make Transform Validation Visible

Keep the demo transform as a single known state:

- Initial position: `(0, 0, 0)`
- Initial rotation: `(0, 0, 0)`
- Initial scale: `(1, 1, 1)`
- Continuous Y-axis or Z-axis rotation only for the visual demo

Validate the model matrix by changing one property at a time:

1. Translation on X: object moves left/right
2. Translation on Y: object moves up/down
3. Uniform scale: object grows/shrinks around the origin
4. Y-axis rotation: object changes apparent width/angle
5. Z-axis rotation: object rotates visibly in the XY plane

Restore the initial values after each manual validation so failures remain easy to isolate.

## 7.4 Runtime and Resource Validation

Run the portable debug executable:

```bash
cmake --build build/portable --target johtoengine
build/portable/bin/Debug/johtoengine
```

Check for:

- One indexed rectangle in the center of the viewport
- Visible continuous rotation
- Stable resize behavior
- No missing or incorrect MVP uniform
- No shader compile, link, or validation error
- No OpenGL draw errors
- Clean shutdown through Escape and window-close events

## 7.5 Clean Build and Documentation

After runtime validation passes:

1. Rebuild the project from a clean build directory or preset
2. Update this plan's remaining checkboxes
3. Mark `docs/RoadMap.md` Phase 2 as completed
4. Record the implementation summary:
   - `Transform.h/.cpp`
   - `Camera.h/.cpp`
   - MVP shader update
   - Window resize integration
   - Indexed rectangle demo

Do not mark Phase 2 complete based on compilation alone.

---

# 8. Testing Strategy

## Minimal Automated Tests

If unit-test infrastructure is introduced later, test:

- Transform default identity
- Transform translation
- Transform rotation
- Transform uniform and non-uniform scale
- Camera default view
- Perspective aspect ratio
- Projection values change at the far and near planes
- Matrix multiplication order

For this phase, runtime checks may be used while the engine lacks a testing framework.

## Runtime Checks

- Rectangle appears in frame
- Rectangle remains undistorted after window resize
- Rotation is visible instead of clipped or hidden
- Camera can see the object from a sensible position
- Escape closes the window
- No resource leak or invalid OpenGL state appears during shutdown

## Suggested Debug Values

Initial values:

```text
Window size: 1280 x 720
FOV: 45 degrees
Near clip: 0.1
Far clip: 100.0
Camera position: (0, 0, 3)
Camera target: (0, 0, 0)
Transform position: (0, 0, 0)
Transform rotation: (0, 0, 0)
Transform scale: (1, 1, 1)
```

Convert 45 degrees to radians in public APIs:

```cpp
const float fovRadians = glm::radians(45.0f);
```

---

# 9. Documentation and Roadmap

After implementation:

- Update this plan with completed checkboxes.
- Update `docs/RoadMap.md`:
  - Change Phase 2 status to `[x] Completed` only when runtime checks pass.
- Add a short implementation summary with:
  - `Transform.h/.cpp`
  - `Camera.h/.cpp`
  - Updated vertex shader
  - Window resize integration
  - MVP demo behavior

Do not mark Phase 2 complete merely because the code compiles.
