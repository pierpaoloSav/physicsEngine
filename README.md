# Physics Engine

A 2D point-mass physics engine written from scratch in C++17, with real-time rendering via [raylib](https://www.raylib.com/).

Built as a learning project to explore the core mechanics behind physics simulation: numerical integration, collision detection, and impulse-based collision resolution.

![Language](https://img.shields.io/badge/language-C%2B%2B17-blue)
![Build](https://img.shields.io/badge/build-CMake-informational)
![Renderer](https://img.shields.io/badge/renderer-raylib-orange)

## Physics Engine (code in core foler)

- **`Obj`** is the abstract base for a rigid body, holding mass, velocity, accumulated force, restitution, and friction coefficients. `ObjAABB` and `ObjCircle` extend it with their specific shape.
- **`Scene`** owns all objects and drives the simulation with a fixed timestep loop, split into a configurable number of substeps and solver iterations for stability.
- **`Collision`** detects overlaps between shape pairs and produces a `Manifold` (penetration depth + contact normal), which is then resolved via impulse resolution and positional correction.
- **`Custom per-frame logic`** can be plugged into the simulation via `Scene::setAction`, which takes a `std::function<void()>`. This lets you pass any callable (e.g. a lambda capturing `this`, as done in `Application`) to be executed automatically on every substep of the physics loop, without modifying `Scene` itself (remember that the loop is executed with timestepping).

### Features

- **Shapes**: axis-aligned bounding boxes (AABB) and circles
- **Collision detection**: AABB–AABB, circle–circle, and AABB–circle
- **Collision resolution**: impulse-based response with restitution and positional correction to prevent sinking
- **Friction**: static and dynamic friction coefficients per object
- **Forces & gravity**: force accumulation, gravity, and manual force application
- **Fixed timestep simulation**: decoupled from frame rate, with configurable substeps and solver iterations
- **Real-time rendering** of the scene via raylib

## Simulation (code in app folder)

The default scene (set up in `Application.cpp`) includes:
- Static floor, ceiling, and walls
- Random Boxes and Circles to spawn with `B` and `C`
- Manual activation of friction with `F` (if F is true, objects will spawn with random coefficients; otherwise, they will have their coefficients set to 0).
- A **controllable block**, movable with `W` `A` `S` `D`

## Getting started

### Prerequisites

- CMake >= 3.14
- A C++17-compliant compiler
- [raylib](https://www.raylib.com/) 5.5 (fetched automatically via CMake if not found locally)

### Build

```bash
git clone https://github.com/pierpaoloSav/physicsEngine.git
cd physicsEngine
cmake -B build
cmake --build build
```

### Run

```bash
./build/PhysicsEngine
```

## Controls

| Key       | Action                                             |
|-----------|-----------------------------------------------------|
| W         | Push the controllable block up                      |
| S         | Push the controllable block down                     |
| A         | Push the controllable block left                     |
| D         | Push the controllable block right                    |
| B         | Spawn a random AABB (random size, mass, position, restitution) |
| C         | Spawn a random circle (random mass, position, restitution) |
| F         | Manual friction activation |
| Backspace | Remove the last object added to the scene            |

## Project structure

```
physicsEngine/
├── CMakeLists.txt
└── src/
    ├── app/
    │   ├── main.cpp
    │   ├── Application.h/.cpp
    │   ├── Window.h/.cpp
    │   └── Renderer.h/.cpp
    └── core/
        ├── physicsEngine.h
        ├── Shape.h/.cpp
        ├── Collision.h/.cpp
        ├── Scene.h/.cpp
        └── MathHelper.h
```