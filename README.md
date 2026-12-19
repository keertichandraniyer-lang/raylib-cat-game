# raylib-cat-game
A 2D falling fish arcade game built with raylib and C++ with custom flip book animations and AABB collision detection 
# 🐱 Cat Fish Catcher

A 2D arcade game built in **C++** using **Raylib**.

Originally planned as a desktop pet, I pivoted to a standalone 2D game first to learn sprite animations, game loops, dynamic object management, and collision detection from scratch.

## 🎥 Demo





https://github.com/user-attachments/assets/71f49679-b06e-49bb-8067-7e96dff5f9fc





## ✨ Features
- **Custom Flipbook Animations:** Idle, walk-left, and walk-right states managed via a custom `Anim` struct.
- **Dynamic Spawning:** Falling fish (blue, gold, silver) managed with `std::vector` and frame-rate independent timing (`GetFrameTime()`).
- **Collision & Scoring:** Scaled AABB hitbox detection (`CheckCollisionRecs`) with live score and miss tracking.

## 🎮 Controls
- **Left Arrow (`←`)**: Move left
- **Right Arrow (`→`)**: Move right

## 🛠️ Built With
- C++
- [Raylib](https://www.raylib.com/)

## 🚀 How to Run

Make sure you have **Raylib** installed, then compile and run from the project directory:

**macOS (Homebrew):**
```bash
g++ main.cpp -o game $(pkg-config --libs --cflags raylib)
./game
