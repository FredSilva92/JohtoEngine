# JohtoEngine Roadmap

## Vision

JohtoEngine is an educational game engine developed to explore Graphics Programming, Engine Programming and modern C++ software architecture.

The project will evolve incrementally, with each phase introducing new concepts while keeping the engine clean and maintainable.

The goal is to understand **how** a game engine works rather than simply reproducing existing engines.

---

# Phase 1 - Foundation

Goal: Build the engine core.

Features:

* Project structure
* CMake modularization
* SDL2 integration
* OpenGL context creation
* Game loop
* Window management
* Input handling
* Delta Time
* Logging
* Basic renderer
* Clear screen
* Render a triangle

Learning objectives:

* Modern C++
* RAII
* SDL2
* OpenGL initialization
* Engine architecture

Status:

* [ ] Planned
* [ ] In Progress
* [ ] Completed

---

# Phase 2 - Rendering Basics

Goal: Build the first rendering pipeline.

Features:

* Vertex Buffers
* Index Buffers
* Vertex Array Objects
* Shaders
* Shader abstraction
* Uniforms
* Camera
* MVP matrices
* Transformations

Learning objectives:

* Rendering Pipeline
* Coordinate Systems
* Matrices
* GPU resources

Status:

* [ ] Planned
* [ ] In Progress
* [ ] Completed

---

# Phase 3 - Assets

Goal: Load external resources.

Features:

* Texture loading
* Image loading
* Model loading
* Assimp integration
* Resource Manager
* Asset Cache

Learning objectives:

* Asset pipelines
* Resource management
* Memory ownership

Status:

* [ ] Planned
* [ ] In Progress
* [ ] Completed

---

# Phase 4 - Scene System

Goal: Represent a complete scene.

Features:

* Scene
* Entity
* Transform
* Scene hierarchy
* Camera system
* Serialization

Learning objectives:

* Scene management
* Data ownership
* Object relationships

Status:

* [ ] Planned
* [ ] In Progress
* [ ] Completed

---

# Phase 5 - ECS

Goal: Introduce the Entity Component System.

Features:

* Entity Registry
* Components
* Systems
* Component queries

Learning objectives:

* Data-oriented design
* Composition over inheritance
* Engine architecture

Status:

* [ ] Planned
* [ ] In Progress
* [ ] Completed

---

# Phase 6 - Physics

Goal: Add basic physics capabilities.

Features:

* Collision detection
* Bounding volumes
* Ray casting
* Rigid bodies
* Physics system

Learning objectives:

* Collision algorithms
* Spatial reasoning
* Physics integration

Status:

* [ ] Planned
* [ ] In Progress
* [ ] Completed

---

# Phase 7 - Advanced Rendering

Goal: Implement modern rendering techniques.

Features:

* Multiple lights
* Shadow mapping
* Deferred rendering
* HDR
* Bloom
* PBR
* Skybox
* Environment maps
* Post-processing

Learning objectives:

* Modern graphics techniques
* GPU optimization
* Physically Based Rendering

Status:

* [ ] Planned
* [ ] In Progress
* [ ] Completed

---

# Phase 8 - Engine Systems

Goal: Improve engine architecture.

Features:

* Event System
* Event Dispatcher
* Resource hot reload
* Threading
* Job System
* Configuration system
* Profiling

Learning objectives:

* Software architecture
* Decoupling
* Engine infrastructure

Status:

* [ ] Planned
* [ ] In Progress
* [ ] Completed

---

# Phase 9 - Tools

Goal: Build tooling around the engine.

Possible tools:

* Scene Editor
* Material Editor
* Asset Pipeline
* Shader Editor
* Resource Browser
* Profiler

Some tools may be implemented in Java to explore tooling development and interoperability with a native C++ engine.

Learning objectives:

* Tool development
* Editor workflows
* Productivity tooling

Status:

* [ ] Planned
* [ ] In Progress
* [ ] Completed

---

# Phase 10 - Polish

Goal: Improve quality and usability.

Features:

* Documentation
* Unit tests
* CI/CD
* Performance improvements
* Code cleanup
* Examples
* Sample scenes

Learning objectives:

* Software quality
* Maintainability
* Professional engineering practices

Status:

* [ ] Planned
* [ ] In Progress
* [ ] Completed

---

# Guiding Principles

Throughout the project, prioritize:

* Clean architecture
* Modular design
* Readable code
* Modern C++ practices
* Continuous learning

Every feature should have a clear educational purpose.

The engine should evolve only when there is a good architectural reason to do so, avoiding unnecessary complexity.

Success is measured by understanding the concepts behind the implementation rather than by the number of implemented features.
