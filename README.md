# 🏓 C++ Ping Pong Game

> A classic Pong game built in **C++17** using **SFML 3.0** — with AI opponent, animated menu, and full unit tests.

---

## 📸 Preview

| Main Menu | Gameplay |
|-----------|----------|
| Animated title with pulsing effect | Arena background with score display |

---

## ✨ Features

- 🎮 **Two modes** — Player vs Computer (AI) or Player vs Player
- ⚡ **Ball acceleration** — speeds up on every paddle hit
- 🏆 **Score system** — first to 7 points wins
- 🎬 **Animated menu** — pulsing title and bouncing demo ball
- 💥 **Flash effect** — screen flashes white on every score
- 🧪 **Unit tested** — 11 tests across 3 functions using doctest

---

## 🎮 Controls

| Key | Action |
|-----|--------|
| `W` / `S` | Player 1 — move up / down |
| `↑` / `↓` | Player 2 — move up / down |
| `1` or `↑` | Select VS Computer (menu) |
| `2` or `↓` | Select VS Player 2 (menu) |
| `SPACE` / `ENTER` | Start game |
| `R` | Play again (game over screen) |
| `M` | Return to main menu |

---

## 📁 Project Structure

```
C-_Ping_pong/
├── CMakeLists.txt
├── src/
│   ├── game.hpp          ← constants, enums, Paddle & Ball structs
│   ├── main.cpp          ← game loop, rendering, input
│   ├── ball.cpp          ← ball movement & collision logic
│   ├── ball.hpp
│   ├── paddle.cpp        ← paddle movement & AI logic
│   └── paddle.hpp
└── tests/
    ├── CMakeLists.txt
    ├── test_paddle.cpp   ← 11 unit tests (doctest)
    └── doctest-master/
        └── doctest/
            └── doctest.h
```

---

## 📦 Dependencies

| Dependency | Version | Notes |
|------------|---------|-------|
| C++ Standard | 17 | Required |
| [SFML](https://www.sfml-dev.org/download.php) | 3.0.2 | MinGW 64-bit build |
| MinGW g++ | 14.2.0 | 64-bit |
| CMake | 3.10+ | Build system |
| doctest | included | Header-only, in `tests/` |

> ⚠️ Download SFML 3.0.2 and place it in:
> `libs/SFML-3.0.2-windows-gcc-14.2.0-mingw-64-bit/`

---

## 🖼️ Assets Required

Place these files next to `pingpong.exe` in the `build/` folder:

| File | Source |
|------|--------|
| `arial.ttf` | Copy from `C:/Windows/Fonts/` |
| `Main menu Background.png` | Provided in project |
| `Playing background.png` | Provided in project |

> The game runs without images — it falls back to a dark blue background.

---

## 🔨 Build Instructions

```bash
mkdir build
cd build
cmake .. -G "MinGW Makefiles"
mingw32-make
pingpong.exe
```

---

## 🧪 Run Tests

```bash
cd build
ctest --output-on-failure
```

**Tests cover:**
- `movePaddle` — movement and wall clamping (4 tests)
- `updateBall` — movement, wall bounces, scoring (5 tests)
- `checkPaddleCollision` — hit detection and speed increase (2 tests)

---

## 🏗️ Architecture

| File | Responsibility |
|------|---------------|
| `game.hpp` | Single source of truth — all constants, enums, structs |
| `ball.cpp` | Physics — movement, bouncing, scoring detection |
| `paddle.cpp` | Movement — human input clamping, AI tracking |
| `main.cpp` | Game loop — events, update, render |

---

## 👨‍💻 Author

**Said** — HSE University, C++ Project 2026
