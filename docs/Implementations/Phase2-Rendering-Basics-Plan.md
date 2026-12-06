# Phase 2 — Rendering Basics Implementation Plan

## Goal

Extend the rendering foundation from drawing one hard-coded triangle to a reusable rendering pipeline supporting vertex/index buffers, shader uniforms, transformations, and cameras.

## Scope

Implement the following features from the roadmap:

- Vertex Buffers
- Index Buffers
- Vertex Array Objects
- Shader abstraction
- Uniforms
- Camera
- MVP matrices
- Transformations

## Completion Criteria

Phase 2 is complete when:

- Both `glDrawArrays` and indexed `glDrawElements` rendering are supported.
- Vertex layouts can be described and attached to a `VertexArray`.
- `Shader` can set common uniform types, including matrices and vectors.
- A camera produces view and projection matrices.
- A transform can produce a model matrix.
- The MVP matrices are passed to a shader and render a colored/transformable rectangle or cube.
- OpenGL resources are RAII-managed and cleanly destroyed.
- The implementation compiles on macOS and the sample renders correctly.
- Rendering tests or runtime checks are documented.
- `docs/RoadMap.md` marks Phase 2 as completed.

## Implementation Steps

### 1. Stabilize Existing Rendering Abstractions

Files:

- `Engine/Rendering/include/JohtoEngine/Rendering/VertexBuffer.h`
- `Engine/Rendering/src/VertexBuffer.cpp`
- `Engine/Rendering/include/JohtoEngine/Rendering/VertexArray.h`
- `Engine/Rendering/src/VertexArray.cpp`
- `Engine/Rendering/include/JohtoEngine/Rendering/IndexBuffer.h`
- `Engine/Rendering/src/IndexBuffer.cpp`
- `Engine/Rendering/include/JohtoEngine/Rendering/Renderer.h`
- `Engine/Rendering/src/Renderer.cpp`

Tasks:

- Review move semantics and default resource states.
- Add explicit enable/disable behavior for vertex attributes.
- Unify buffer binding behavior and prevent use of an uninitialized buffer.
- Add typed vertex layout support with an attribute/layout structure.
- Add `Renderer::DrawIndexed()` using `glDrawElements`.
- Use a scoped or explicit binding pattern so the draw API restores or leaves no ambiguous state.
- Keep all raw OpenGL calls inside the Rendering module.

### 2. Complete the Shader Abstraction

Files:

- `Engine/Rendering/include/JohtoEngine/Rendering/Shader.h`
- `Engine/Rendering/src/Shader.cpp`

Tasks:

- Add uniform location lookup and caching.
- Add overloads for:
  - `SetUniform(const std::string&, int)`
  - `SetUniform(const std::string&, float)`
  - `SetUniform(const std::string&, const glm::vec2&)`
  - `SetUniform(const std::string&, const glm::vec3&)`
  - `SetUniform(const std::string&, const glm::vec4&)`
  - `SetUniform(const std::string&, const glm::mat4&)`
- Add uniform cache invalidation when a shader program is reloaded.
- Preserve meaningful shader compilation/linking failure states.
- Move shader diagnostics to a rendering-owned return value or logger-neutral mechanism.

Suggested public API:

```cpp
void SetUniformInt(const std::string& name, int value);
void SetUniformFloat(const std::string& name, float value);
void SetUniformVec3(const std::string& name, const glm::vec3& value);
void SetUniformMat4(const std::string& name, const glm::mat4& value);
GLuint GetId() const;
```

### 3. Introduce a Transform

Recommended files:

```text
Engine/Rendering/include/JohtoEngine/Rendering/Transform.h
Engine/Rendering/src/Transform.cpp
```

Tasks:

- Store position, rotation, and scale.
- Provide getters and setters for all values.
- Build the model matrix from translation, rotation, and scale:

```cpp
glm::mat4 model = glm::translate(glm::mat4(1.0f), position);
model = model * glm::toMat4(rotation);
model = glm::scale(model, scale);
```

- Use degrees or radians consistently, preferably radians in public APIs.
- Start with Euler angles or a quaternion. A quaternion is preferable for a reusable engine.

### 4. Introduce a Camera

Recommended files:

```text
Engine/Rendering/include/JohtoEngine/Rendering/Camera.h
Engine/Rendering/src/Camera.cpp
```

Tasks:

- Add position and orientation state.
- Implement perspective projection.
- Support aspect ratio updates from window resize events.
- Expose `GetViewMatrix()` and `GetProjectionMatrix()`.
- Optionally add look-at, forward, and right vector helpers.

Example API:

```cpp
class Camera
{
public:
    Camera(float fieldOfViewDegrees,
           float aspectRatio,
           float nearClip,
           float farClip);

    void SetPosition(const glm::vec3& position);
    void SetRotation(const glm::vec3& rotationDegrees);
    void SetAspectRatio(float aspectRatio);

    glm::mat4 GetViewMatrix() const;
    glm::mat4 GetProjectionMatrix() const;
};
```

### 5. Add MVP Matrix Support

Tasks:

- Load the existing position shader or add a dedicated Phase 2 shader pair.
- Use an MVP uniform in the vertex shader.
- Add model, view, and projection uniforms where useful.
- Construct:

```cpp
const glm::mat4 mvp = projection * view * model;
shader.SetUniformMat4("u_MVP", mvp);
```

- Render a transformable rectangle using two triangles and an index buffer.
- Render a cube using 24 or 36 vertices/indices to demonstrate depth and transformations.
- Enable depth testing if the cube is used:

```cpp
glEnable(GL_DEPTH_TEST);
glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
```

### 6. Replace the Temporary Triangle Setup

Update `Engine/Core/src/Engine.cpp` as necessary:

- Keep triangle/mesh setup as engine demo state for now.
- Move reusable mesh resources into the Rendering module.
- Add a small `Mesh` abstraction only if it reduces duplication and is not a premature ECS concept.
- Do not add scene/ECS ownership before Phase 4 or Phase 5.

### 7. Improve Asset and Shader Paths

Tasks:

- Preserve a portable relative asset-path strategy.
- Add a clearer shader asset location or asset root helper.
- Ensure shader loading works from the executable working directory on macOS and Windows.
- Add meaningful failure reporting for missing shader files and compiler/linker errors.

### 8. Verify Rendering Behavior

Automated checks:

- Build with the macOS Debug preset.
- Run the existing CMake build before further implementation.
- Build with the Windows preset if available.
- Confirm there are no warnings promoted to failures.

Runtime checks:

- Window opens at the configured viewport size.
- Indexed geometry renders correctly.
- Camera perspective is visible and stable.
- Object translation, rotation, and scale visibly affect the output.
- Escape closes the window cleanly.
- No OpenGL resources leak on shutdown.
- `glGetError`/debug output reports no draw or state errors during validation.

## Implementation Checklist

Work through Phase 2 in the following order.

### Step 1 — Stabilize Rendering Resources

- [x] Review vertex arrays, vertex buffers, and index buffers.
- [x] Verify resource move semantics and default states.
- [x] Add explicit vertex-layout support.
- [x] Add explicit enable/disable methods for vertex attributes.
- [x] Add `Renderer::DrawIndexed()` using `glDrawElements()`.
- [x] Ensure all raw OpenGL operations remain in the Rendering module.

### Step 2 — Complete the Shader Abstraction

- [x] Cache uniform locations in `Shader`.
- [x] Add integer, float, vector, and matrix uniform setters.
- [x] Invalidate cached uniforms when a shader program is reloaded.
- [x] Preserve shader compilation and linking error information.
- [x] Add `GLuint GetId() const` if required by the rendering API.

### Step 3 — Add Transform Support

- [ ] Create `Transform.h` and `Transform.cpp`.
- [ ] Store position, rotation, and scale.
- [ ] Add getters and setters.
- [ ] Build model matrices from translation, rotation, and scale.
- [ ] Define radians or degrees as a consistent public convention.

### Step 4 — Add Camera Support

- [ ] Create `Camera.h` and `Camera.cpp`.
- [ ] Store position and orientation.
- [ ] Add perspective projection.
- [ ] Expose view and projection matrices.
- [ ] Update the projection aspect ratio when the window resizes.

### Step 5 — Add MVP Matrix Support

- [ ] Add an MVP uniform to a Phase 2 vertex shader.
- [ ] Pass model, view, and projection matrices to the shader.
- [ ] Build the MVP matrix using `projection * view * model`.
- [ ] Verify the matrix order and shader uniform name.

### Step 6 — Replace the Triangle Demo

- [ ] Render a single indexed rectangle.
- [ ] Apply a `Transform` to the rectangle.
- [ ] Use a `Camera` for perspective rendering.
- [ ] Optionally render a cube.
- [ ] Enable depth testing for 3D geometry.

### Step 7 — Verify Resources and Platform Behavior

- [ ] Build with the macOS Debug preset.
- [ ] Build with the Windows Debug preset when available.
- [ ] Verify shader files load from the application working directory.
- [ ] Verify indexed geometry, camera, transforms, Escape, and shutdown behavior.
- [ ] Confirm resource destruction and the absence of OpenGL draw/state errors.

### Step 8 — Complete Phase 2

- [ ] Run all documented runtime checks.
- [ ] Document platform verification status.
- [ ] Update `docs/RoadMap.md` to mark Phase 2 completed.
- [ ] Update this plan with any implementation decisions or deviations.

## Suggested File Structure

```text
Engine/Rendering/
├── include/JohtoEngine/Rendering/
│   ├── Camera.h
│   ├── IndexBuffer.h
│   ├── Renderer.h
│   ├── Shader.h
│   ├── Transform.h
│   ├── VertexArray.h
│   └── VertexBuffer.h
└── src/
    ├── Camera.cpp
    ├── IndexBuffer.cpp
    ├── Renderer.cpp
    ├── Shader.cpp
    ├── Transform.cpp
    ├── VertexArray.cpp
    └── VertexBuffer.cpp

Assets/Shaders/
├── Basic.vert
├── Basic.frag
├── Triangle.vert
└── Triangle.frag
```

## Suggested Delivery Order

1. Add indexed drawing to `Renderer`.
2. Improve shader uniform support.
3. Add a `Transform` matrix class.
4. Add a `Camera` matrix class.
5. Add MVP shader support.
6. Replace the hard-coded triangle draw with an indexed rectangle or cube.
7. Verify resize, depth, Escape, and shutdown behavior.
8. Update the roadmap and this implementation plan.

## Recommended First Milestone

Before implementing every roadmap feature, complete the smallest vertical slice:

- A single indexed rectangle.
- A shader uniform `u_MVP`.
- A transform with position and scale.
- A perspective camera.
- Window aspect ratio updates.

This proves the full rendering pipeline before adding a larger mesh or camera feature set.
