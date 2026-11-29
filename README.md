# The Last Train

A deterministic, multi-module C++17 console simulation and rescue-mission puzzle game built using strictly procedural programming, fixed-size multi-dimensional C-style arrays, and pass-by-reference state management.

---

## 1. Mission Overview
The player is trapped inside a 5-floor, 20-room facility (`F1-R1` to `F5-R4`) with limited **Energy (100)** and **Time (50)**. To achieve full mission victory (**520 / 520 points**), the player must:
1. Navigate corridors, locked doors, windows, staircases, and two vertical lift systems.
2. Collect the **Master Key (`<`)** to unlock the restricted Floor 3 door.
3. Repair **Lift 2** by collecting the **Fuse (`*`)**, installing it at the Control Panel (`F3-R4`), and acquiring the **Lift Pass (`(`)** (or utilizing the Emergency Access Card (`$`) for up to 3 emergency rides).
4. Treat and rescue the **Injured Passenger (`!`)** in `F4-R1` using the **Medical Kit (`%`)**.
5. Secure the **Stranded Cat (`~`)** in `F3-R3` using the **Cat Carrier (`@`)**.
6. Inspect rooms to uncover three hidden numeric clues (**`4`**, **`2`**, **`7`**), unlock the security cabinet in `F5-R1` with code `427`, retrieve the **Train Key (`^`)**, and board the train at **`F5-R2`**.

---

## 2. Project Directory Structure
```text
The_Last_Train_Skeleton_Final/
├── CMakeLists.txt              # CMake build configuration (C++17)
├── README.md                   # Project documentation and build instructions
├── data/
│   ├── building.txt            # 5-floor ASCII facility map, lifts, stairs, items & clues
│   └── initial-state.txt       # Initial energy, time, score, inventory, and objective flags
├── docs/
│   └── console_ui.png          # Terminal gameplay & dashboard screenshot
├── include/
│   ├── config.h                # Global constants, capacity bounds, costs, and point values
│   ├── state.h                 # Entity symbols, connection codes, and objective flag indices
│   ├── physics.h               # Traversal validation, inventory array ops, resource clamping
│   ├── switches.h              # Lift access rules, door/fuse/cabinet puzzle logic
│   ├── simulator.h             # Core simulation loop and command dispatch declarations
│   ├── level.h                 # Map and initial-state file parser declarations
│   ├── logger.h                # Action logging, save/load serialization, summary report
│   └── viewer_iface.h          # Console dashboard, map renderer, and UI prompts
├── out/
│   ├── savegame.txt            # Serialized mid-game checkpoint file
│   └── game_summary.txt        # Automated end-of-session audit report
└── src/core/
    ├── main_core.cpp           # Entry point, stack-allocated state arrays, module wiring
    ├── physics.cpp             # Movement adjacency, inventory shifting, energy/time math
    ├── switches.cpp            # Lift 1 & 2 gates, fuse installation, "427" code verification
    ├── simulator.cpp           # Turn-based command parser and win/loss evaluation
    ├── level.cpp               # Deterministic file loader for building.txt & initial-state.txt
    ├── logger.cpp              # File I/O for savegame.txt and game_summary.txt
    └── viewer_iface_core.cpp   # ASCII facility map and status HUD renderer
```

---

## 3. Build & Run Instructions

### Using `g++` (MinGW / GCC / Clang)
From the project root directory, run:
```bash
g++ -std=c++17 -Wall -Wextra -Iinclude src/core/*.cpp -o last_train.exe
./last_train.exe
```

### Using CMake
```bash
mkdir build && cd build
cmake ..
cmake --build .
./last_train
```

---

## 4. Gameplay Commands
| Command | Syntax | Resource Cost | Description |
| :--- | :--- | :--- | :--- |
| **Move** | `move <floor> <room>` | Door/Stairs: `-2E, -1T`<br>Window: `-3E, -2T`<br>Lift 1/2: `-4E, -3T` | Move to an adjacent connected room, staircase, or lift stop. |
| **Inspect** | `inspect` | `-1 Energy, -1 Time` | Search the current room for items, entities, and hidden clue digits (`4`, `2`, `7`). |
| **Collect** | `collect <symbol>` | `-1 Energy, -1 Time` | Pick up an item into inventory or auto-apply resource consumables (`)`, `\`, `&`). |
| **Use** | `use <symbol>` | `-1 Energy, -1 Time` | Use an inventory item at its target location (`*` at `F3-R4`, `%` at `F4-R1`, `@` at `F3-R3`, `^` at `F5-R2`). |
| **Unlock** | `unlock <code>` | `-1 Energy, -1 Time` | Enter the 3-digit code (`427`) at the `F5-R1` cabinet after finding all three clues. |
| **Map** | `map` | Free | Display the 5-floor ASCII facility map and current player coordinates. |
| **Save / Load** | `save` / `load` | Free | Save current progress to `out/savegame.txt` or restore from checkpoint. |
| **Help / Quit** | `help` / `quit` | Free | Display command reference or terminate the simulation and generate `out/game_summary.txt`. |

---

## 5. Architecture & Design Highlights
* **Zero `struct` / Zero Heap Allocation:** All state is represented via primitive variables and fixed-capacity C-style arrays (`horizontalConn[5][3]`, `roomEntities[5][4][5]`, `entityCounts[5][4]`, `inventory[10]`, `objectives[16]`) allocated on the stack in `main_core.cpp` and passed by reference/pointer.
* **Deterministic Execution:** No `rand()` or time-seeded behavior is used. Identical command sequences against `data/building.txt` and `data/initial-state.txt` always produce identical resource transitions, scores, and summary logs.
* **Modular Separation:** Physics rules (`physics.cpp`), puzzle/gate state (`switches.cpp`), simulation control (`simulator.cpp`), file parsing (`level.cpp`), persistence (`logger.cpp`), and presentation (`viewer_iface_core.cpp`) are decoupled behind clean header interfaces.