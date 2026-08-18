# JohtoEngine Coding Guidelines

## Purpose

This document defines the coding standards and design principles used throughout JohtoEngine.

The objective is to keep the codebase clean, consistent, maintainable and easy to understand.

Readability is preferred over cleverness.

---

# Language Standard

* C++20
* CMake 3.20+
* OpenGL 4.1+
* SDL2
* GLAD
* GLM

---

# General Principles

Always prefer:

* Readability
* Simplicity
* Explicit code
* Small classes
* Small functions
* Clear naming

Avoid premature optimization.

Optimize only after identifying a real performance bottleneck.

---

# SOLID Principles

Whenever practical, follow the SOLID principles.

* Single Responsibility Principle
* Open/Closed Principle
* Liskov Substitution Principle
* Interface Segregation Principle
* Dependency Inversion Principle

Not every class needs every principle, but they should guide architectural decisions.

---

# RAII

All resources must follow RAII(Resource Acquisition Is Initialization) whenever possible.

Good examples:

* SDL_Window
* SDL_GLContext
* OpenGL Buffers
* OpenGL Textures
* OpenGL Shaders

Prefer automatic lifetime management instead of explicit `Initialize()` / `Shutdown()` pairs where appropriate.

---

# Naming Conventions

## Classes

Use PascalCase.

```cpp
class Renderer;
class Window;
class Shader;
class Texture;
```

---

## Methods

Use PascalCase.

```cpp
Initialize()
Shutdown()
Create()
Destroy()
Update()
Render()
Draw()
Load()
Save()
```

---

## Variables

Use camelCase.

```cpp
deltaTime
frameTime
windowWidth
windowHeight
```

---

## Member Variables

Prefix member variables with `m_`.

```cpp
m_window
m_renderer
m_deltaTime
m_shader
```

---

## Constants

Prefer `constexpr`.

```cpp
constexpr int WindowWidth = 1280;
constexpr float Pi = 3.14159265f;
```

Avoid `#define` for constants.

---

## Enums

Always use `enum class`.

```cpp
enum class RenderMode
{
    Forward,
    Deferred
};
```

---

# File Organization

One public class per file.

Example:

```text
Renderer.h
Renderer.cpp
```

Avoid placing multiple unrelated classes in the same file.

---

# Include Order

Prefer the following order:

```cpp
#include "ProjectHeader.h"

#include <StandardLibrary>

#include <ThirdPartyLibrary>
```

Example:

```cpp
#include "Renderer.h"

#include <vector>
#include <memory>

#include <glad/glad.h>
#include <glm/glm.hpp>
```

---

# Header Files

Headers should contain declarations only.

Implementation belongs in `.cpp` files.

Use `#pragma once`.

---

# Smart Pointers

Prefer smart pointers over raw pointers.

Use:

* std::unique_ptr
* std::shared_ptr

Avoid owning raw pointers.

Raw pointers are acceptable only for:

* non-owning references
* external APIs
* OpenGL handles

---

# References

Prefer references whenever null is not allowed.

```cpp
void Render(Scene& scene);
```

Instead of:

```cpp
void Render(Scene* scene);
```

---

# const Correctness

Use `const` whenever possible.

```cpp
void Draw(const Mesh& mesh);
```

Member functions that do not modify the object should also be marked `const`.

```cpp
int Width() const;
```

---

# auto

Use `auto` when it improves readability.

Good:

```cpp
auto iterator = meshes.begin();
```

Avoid:

```cpp
auto value = 42;
```

when the type is already obvious.

---

# Functions

Keep functions short.

Prefer functions with a single responsibility.

Large functions should be split into smaller private methods.

---

# Classes

Classes should have one clear responsibility.

Large "God Classes" should be avoided.

---

# Inheritance

Prefer composition over inheritance.

Only use inheritance when there is a true "is-a" relationship.

---

# Error Handling

Recoverable errors:

* return values
* std::optional
* std::expected (when available)

Fatal initialization failures should provide meaningful log messages.

---

# Logging

Never use `std::cout` directly outside temporary debugging.

Engine logging should eventually go through the logging system.

Example:

```cpp
LOG_INFO("Renderer initialized.");
```

---

# Assertions

Use assertions to detect programming errors.

Do not use assertions for normal runtime error handling.

---

# Comments

Code should explain **how**.

Comments should explain **why**.

Avoid commenting obvious code.

Bad:

```cpp
// Increment i
i++;
```

Good:

```cpp
// OpenGL requires buffers to be recreated after a context loss.
```

---

# Module Responsibilities

Each module owns a well-defined responsibility.

Core

* Engine lifecycle
* Events
* Time
* Logging
* Input

Platform

* SDL
* Operating System abstraction

Rendering

* OpenGL
* Renderer
* Shaders
* Textures
* Meshes

Scene

* Entities
* Scene hierarchy

Resources

* Asset loading
* Resource management

Physics

* Collision
* Physics simulation

ECS

* Components
* Systems
* Registry

Modules should communicate through well-defined interfaces.

Avoid unnecessary dependencies.

---

# OpenGL

OpenGL functions should remain inside the Rendering module.

Other modules should never call OpenGL directly.

---

# Third-Party Libraries

Third-party libraries should remain isolated.

Examples:

* SDL
* GLM
* Assimp
* stb_image

Avoid exposing third-party APIs throughout the engine.

---

# Formatting

Use consistent indentation.

Opening braces should appear on a new line.

Example:

```cpp
if (condition)
{
    DoSomething();
}
```

Always use braces, even for single-line statements.

---

# Philosophy

JohtoEngine is an educational project.

The goal is to understand how modern game engines are designed.

When faced with two solutions:

* choose the one that is easier to understand;
* choose the one that produces cleaner architecture;
* only optimize when there is measurable evidence that optimization is required.

Readable code is considered a feature.
