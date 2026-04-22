# Geometry Wars Clone (C++ / SFML)

A 2D arcade-style shooter inspired by Geometry Wars, built using C++ and SFML. Demonstrates the use of Entity-Component-System design philosophy.

## Features
- Real-time game loop
- Entity management (player, enemies, bullets)
- Collision detection
- Increasing difficulty system

## Tech Stack
- C++
- SFML

## How to Run
1. Install SFML
2. Open the project in Visual Studio
3. Build and run the solution

## Project Structure
- `Game.cpp` – main game loop and logic
- `Entity.cpp` – entity definitions
- `EntityManager.cpp` – manages game objects
- `main.cpp` – entry point
- `Vec2.cpp` - helper class representing a point in plane

## What I Learned
- Real-time system design (game loop)
- Event-driven programming
- Managing multiple entities efficiently
- Debugging performance issues

## Future Improvements
- Add sound effects
- Improve physics
- Better enemy AI
- Better collision system using AABB