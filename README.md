# Infinite Drive 🚗💨

A synthwave-inspired infinite driving game built with C++ and Raylib.

## 🎮 Features

- **Pseudo-3D infinite road** that never ends
- **4 visual vibes** — Synthwave, Neon City, Purple Haze, Sunset Strip
- **Day/night cycle** that shifts dynamically as you drive
- **Boost system** — tap SPACE for a nitro burst with exhaust flames
- **Oncoming traffic** — dodge cars coming the other way or it's game over
- **3 camera modes** — Third Person, First Person, Hood cam
- **Neon speedometer** with color-coded arc
- **Rain mode** with wet road reflections
- **Street lamps, palm trees, neon grid** roadside scenery
- **Brake lights** that glow on deceleration
- **Headlight beams** at night
- **Speed lines** and screen edge glow at high speed

## 🕹️ Controls

| Key | Action |
|-----|--------|
| `↑` | Accelerate |
| `↓` | Brake |
| `←` `→` | Change lane |
| `SPACE` | Boost / Nitro |
| `Q` | Cycle camera (Third Person → First Person → Hood) |
| `V` | Cycle visual vibe |
| `P` | Pause |
| `R` | Toggle rain / Restart after crash |
| `ESC` | Quit |

## 🛠️ Build Instructions

### Prerequisites
- CMake 3.16+
- MinGW64 / GCC (via MSYS2)
- Git
- CLion (recommended) or any CMake-compatible IDE

### Steps

```bash
git clone https://github.com/kulkarnisankalp598-png/InfiniteDrive.git
cd InfiniteDrive
cmake -B build -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
./build/CarGame.exe
```

Raylib is downloaded automatically via CMake FetchContent — no manual install needed.

## 🗂️ Project Structure
InfiniteDrive/
├── CMakeLists.txt
├── assets/              # Car model and textures
├── include/
│   ├── Car.hpp
│   ├── DayNight.hpp
│   ├── Effects.hpp
│   ├── Game.hpp
│   ├── OncomingTraffic.hpp
│   ├── Road.hpp
│   └── Season.hpp
└── src/
├── main.cpp
├── Car.cpp
├── DayNight.cpp
├── Effects.cpp
├── Game.cpp
├── OncomingTraffic.cpp
├── Road.cpp
└── Season.cpp
## 🧰 Built With

- [C++17](https://en.cppreference.com/w/cpp/17)
- [Raylib 5.0](https://www.raylib.com/) — 3D rendering, input, audio
- CMake FetchContent — automatic dependency management

## 📸 Vibes

- **Synthwave** — deep purple sky, neon pink rumble strips, cyan lane lines
- **Neon City** — dark blue night, teal accents, green trees
- **Purple Haze** — rich violet atmosphere, magenta center lines
- **Sunset Strip** — warm orange horizon, golden lane markings

## 👤 Author

Sankalp Kulkarni — [@kulkarnisankalp598-png](https://github.com/kulkarnisankalp598-png)

