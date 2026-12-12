# Dino

> small practice project for qt c++

A small Chrome-dino–style endless runner built with **Qt 6** and the **Qt Graphics View** framework (C++). Jump over cacti and duck past birds for as long as you can — the game speeds up the longer you survive.

## Features

- **Endless runner gameplay** — a dino runs in place while obstacles scroll toward it; survive as long as possible.
- **Two obstacle types**
  - **Trees** — sized randomly (roughly 50–65 px tall) and spawned on the ground. Jump over them.
  - **Birds** — spawned at a random altitude (~70–75 px above the ground). Time your jump to pass underneath.
- **Progressive difficulty** — obstacle speed ramps up from 7→10 px/frame (trees) and 8→11 px/frame (birds) at 0.0015 px/frame², reaching maximum difficulty after about 32 seconds.
- **Randomized spawning** — a new obstacle appears every 60–100 frames, with a 50/50 chance of tree or bird.
- **Physics-based jumping** — gravity of 1 px/frame² with an initial jump velocity of −18 px/frame.
- **Collision detection** — touching an obstacle ends the run and shows `GAME OVER`.
- **Live scoring** — points accumulate with distance travelled and are shown on an LCD display in-game.
- **Session high score** — the best score of the session is kept on the welcome screen.
- **Pause / resume** — the game pauses automatically when the game page is hidden and restarts when shown again.
- **Smooth 60 FPS loop** — driven by a single timer that updates the player, obstacles, spawner and score each frame.

## Controls

| Action | Input |
| --- | --- |
| Jump | `Space` |
| Restart | **Restart** button |
| Back to menu | **Back** button |

Buttons are set to `NoFocus`, so pressing `Space` never triggers a focused button by accident.

## Screens

- **Welcome screen** — shows the highest score of the session with **Play** and **Exit** buttons.
- **Game screen** — a 781×461 scene with a scrolling ground line, a sun, current score, a state label (`RUNNING` / `JUMPING` / `GAME OVER`) and **Restart** / **Back** buttons.

## Building

Requirements:

- **CMake** ≥ 3.19
- **Qt 6.5** or newer with the `Core` and `Widgets` modules (the project was developed against Qt 6.10.3, MSVC 2022 64-bit)
- A C++17-capable compiler

Using the command line:

```sh
cmake -S . -B build
cmake --build build
```

Alternatively, open `CMakeLists.txt` directly in Qt Creator and build from there.

## Project structure

| File | Purpose |
| --- | --- |
| `main.cpp` | Creates the two windows and wires them to each other. |
| `widget.h` / `widget.cpp` / `widget.ui` | Welcome screen: Play/Exit, highest-score LCD. |
| `dino.h` / `dino.cpp` / `dino.ui` | Game page and the `Dino` player class: physics, obstacle spawning, scoring, game-over handling. |
| `assets/dino.png`, `assets/obstacle_tree.png`, `assets/obstacle_bird.png`, `assets/sun.png` | Game sprite assets. |

`Widget` and `dino` hold pointers to each other (`dinoPtr` / `widgetPtr`) to hand control back and forth between the menu and the game.

## Notes and limitations

- **Assets load relative to the working directory** — `dino.cpp` loads the PNGs from `assets/`, so the game must be launched with the project root as its working directory. Qt Creator defaults to the build folder, where `assets/` does not exist; set **Projects → Run → Working directory** to the project root, or copy `assets/` next to the executable.
- **High score is not persisted** — it lives in memory only and resets when the application closes.
- **Sprites are static** — there is no frame animation; the dino and obstacles use a single image each.
