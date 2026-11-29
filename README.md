# Snake Evolution – Ultimate Arcade Game

A modern, neon-styled 2D arcade upgrade of a classic C console Snake game, built with **C11** and **Raylib 6.2.0** for Windows.

## Features

- **Neon Arcade Visuals**: Dark cyber backdrop with animated scrolling grid, 3 selectable color themes (`Cyber Neon`, `Synthwave`, `Toxic Plasma`), glowing rounded snake segments with eyes and animated tongue, pulsing food & power-ups, particle bursts, floating score pop-ups, screen shake, and smooth fade transitions.
- **4 Game Modes**:
  - **Classic Mode**: 10 progressive levels with classic growth and obstacles.
  - **Time Challenge**: 90-second countdown; collecting food adds bonus time (`+4s` normal, `+8s` bonus).
  - **Obstacle Mode**: Dense procedural neon barrier mazes from Level 1 to 10.
  - **Survival Mode**: Endless escalating speed and dynamic hazards.
- **5 Power-Ups**:
  - `SPD` **Speed Boost**: Temporary speed surge + `+15` bonus points.
  - `SLW` **Slow Motion**: Temporary precision slow-down.
  - `2X` **Double Score**: 2x points on all food for 10 seconds.
  - `+50` **Mega Feast**: Instant `+50` points and guaranteed bonus food spawn.
  - `SHD` **Invincibility Shield**: Pass safely through obstacles/tail and wrap across walls for 7 seconds.
- **Procedural Audio**: Synthesized in-memory sound effects (food, bonus, power-up, level-up, click, pause, game over, victory) and a looping synthwave background track with live Music/SFX toggles.
- **Save System**: Automatically persists high scores (`highscore.txt`) and player settings + top-5 leaderboard (`snake_save.dat`).

## Controls

| Key | Action |
| --- | --- |
| `W` / `Up Arrow` | Move Up |
| `S` / `Down Arrow` | Move Down |
| `A` / `Left Arrow` | Move Left |
| `D` / `Right Arrow` | Move Right |
| `P` / `Space` / `Esc` | Pause / Resume |
| `R` / `M` / `X` | Restart / Main Menu / Exit (on end screen) |

## Project Structure

```text
sanke_game/
├── .vscode/
│   ├── c_cpp_properties.json
│   ├── launch.json
│   └── tasks.json
├── game.h
├── game.c
├── graphics.h
├── graphics.c
├── menu.h
├── menu.c
├── main.c
└── .gitignore
```

## Build & Run (Windows / MSYS2 UCRT64 + VS Code)

1. Install Raylib in MSYS2 UCRT64:
   ```bash
   pacman -Sy --noconfirm --needed mingw-w64-ucrt-x86_64-raylib
   ```
2. Compile with GCC:
   ```powershell
   C:\msys64\ucrt64\bin\gcc.exe -Wall -Wextra -std=c11 -O2 main.c game.c graphics.c menu.c -o snake_evolution.exe -IC:\msys64\ucrt64\include -LC:\msys64\ucrt64\lib -lraylib -lopengl32 -lgdi32 -lwinmm
   ```
3. Run in VS Code terminal:
   ```powershell
   $env:PATH = "C:\msys64\ucrt64\bin;$env:PATH"; .\snake_evolution.exe
   ```
   Or press **`Ctrl + Shift + B`** to build and **`F5`** to run/debug directly in VS Code.
