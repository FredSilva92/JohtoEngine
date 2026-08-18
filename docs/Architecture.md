# JohtoEngine Architecture

## Overview

JohtoEngine is an educational game engine written in **C++20** using **OpenGL** and **SDL2**.

The objective of the project is not only to learn Graphics Programming, but also to understand how a modern game engine is architected and built.

The project is organized as a collection of independent modules, each with a clear responsibility.

---

# High-Level Architecture

```text
JohtoEngine/
│
├── CMakeLists.txt
│
├── Engine/
│   ├── CMakeLists.txt
│   │
│   ├── Core/
│   │   ├── CMakeLists.txt
│   │   ├── include/
│   │   └── src/
│   │
│   ├── Platform/
│   │   ├── CMakeLists.txt
│   │   ├── include/
│   │   └── src/
│   │
│   ├── Rendering/
│   │   ├── CMakeLists.txt
│   │   ├── include/
│   │   └── src/
│   │
│   ├── Scene/
│   │   ├── CMakeLists.txt
│   │   ├── include/
│   │   └── src/
│   │
│   ├── Resources/
│   │   ├── CMakeLists.txt
│   │   ├── include/
│   │   └── src/
│   │
│   ├── ECS/
│   │   ├── CMakeLists.txt
│   │   ├── include/
│   │   └── src/
│   │
│   └── Physics/
│       ├── CMakeLists.txt
│       ├── include/
│       └── src/
│
├── Sandbox/
│   ├── CMakeLists.txt
│   └── src/
│       └── main.cpp
│
├── Tools/
│   ├── SceneEditor/
│   ├── AssetPipeline/
│   ├── MaterialEditor/
│   └── Profiler/
│
├── Assets/
│
├── Docs/
│
├── External/
│
└── README.md
```

---

# Why this architecture?

The engine itself is a reusable library.

Applications such as the Sandbox, future games, or editor tools should depend on the engine rather than containing engine code themselves.

```text
             Sandbox
                 │
                 │
      ┌──────────┴──────────┐
      │                     │
  Scene Editor         Future Game
      │                     │
      └──────────┬──────────┘
                 │
                 ▼
            JohtoEngine
```

This separation keeps the engine reusable and encourages clean interfaces between modules.

---

# Module Responsibilities

## Core

Provides the engine's foundation.

Responsibilities:

* Engine
* Application
* Game Loop
* Time
* Input
* Events
* Logging
* Assertions
* Configuration

Core must **not** depend on Rendering.

---

## Platform

Abstracts platform-specific APIs.

Examples:

* SDL Window
* SDL Input
* SDL Events
* File System
* Clipboard
* Operating System integration

The goal is to isolate SDL and other platform libraries from the rest of the engine.

---

## Rendering

Responsible for every OpenGL operation.

Responsibilities:

* Renderer
* Shader
* Mesh
* Texture
* Material
* Camera
* Buffers
* Framebuffers
* Lighting
* Shadow Mapping
* Post Processing

OpenGL calls should remain inside this module.

---

## Scene

Represents the world.

Responsibilities:

* Scene
* Entity
* Transform
* Scene Hierarchy
* Scene Serialization

---

## ECS

Entity Component System implementation.

Responsibilities:

* Registry
* Components
* Systems

Rendering and Physics should use the ECS, but the ECS should remain independent from them.

---

## Physics

Responsible for physics simulation.

Possible responsibilities:

* Collision Detection
* Ray Casting
* Rigid Bodies
* Broad Phase
* Narrow Phase

Initially this module may only contain collision detection and expand over time.

---

## Resources

Responsible for loading and caching assets.

Responsibilities:

* Resource Manager
* Texture Loader
* Model Loader
* Shader Loader
* Asset Cache

---

# Module Independence

Every major module owns its own CMake project.

Example:

```text
Rendering/
│
├── include/
├── src/
└── CMakeLists.txt
```

Each module is compiled as its own library (target).

Benefits:

* Better separation of responsibilities
* Faster incremental compilation
* Easier maintenance
* Cleaner dependency graph
* Improved scalability

---

# Dependency Rules

Dependencies should always point toward lower-level modules.

```text
Sandbox
    │
    ▼
JohtoEngine
    │
    ├── Core
    ├── Platform
    ├── Rendering
    ├── Scene
    ├── Resources
    ├── ECS
    └── Physics
```

Allowed examples:

* Rendering → Core
* Rendering → Platform
* Scene → Core
* Physics → Core
* Physics → Scene
* Resources → Core

Avoid dependencies such as:

* Core → Rendering
* Core → Physics
* Platform → Rendering
* Scene → Rendering

---

# Sandbox

Sandbox is **not** part of the engine.

Its purpose is to:

* test new engine features;
* validate rendering systems;
* experiment with APIs;
* serve as an example application using the engine.

The engine should always remain usable independently of the Sandbox.

---

# Tools

The Tools directory contains standalone applications.

Examples:

* Scene Editor
* Material Editor
* Asset Pipeline
* Profiler

Each tool should reuse the engine whenever possible.

Some tools may eventually be written in Java (for example, JavaFX-based tooling) while communicating with the engine through well-defined interfaces.

---

# Long-Term Roadmap

## Phase 1

* Window
* OpenGL Context
* Renderer
* Triangle
* Camera

## Phase 2

* Shader System
* Texture System
* Meshes
* Model Loading

## Phase 3

* Materials
* Lighting
* Resource Manager

## Phase 4

* Scene Graph
* ECS
* Physics

## Phase 5

* Shadow Mapping
* Deferred Rendering
* Post Processing
* PBR

## Phase 6

* Editor Tools
* Asset Pipeline
* Material Editor

---

# Design Principles

The engine should follow these principles whenever practical.

* Modern C++20
* RAII
* SOLID
* Composition over inheritance
* Single Responsibility Principle
* Low coupling
* High cohesion
* Clear module boundaries
* Readability before optimization

The goal is to build an engine that is educational, maintainable, and representative of modern software engineering practices rather than to compete with production engines.
