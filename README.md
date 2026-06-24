# Xonix Game — Professional Edition

A territory-capturing arcade game built from scratch in C++ using SFML, featuring 10+ custom data structure implementations, multiplayer support, ELO-based matchmaking, tournament brackets, and a full authentication system.

> Built as part of the Data Structures course at FAST National University (3rd Semester).

![Main Menu](screenshots/image.png)

---

## Table of Contents

- [What is Xonix?](#what-is-xonix)
- [Features](#features)
- [Data Structures Used](#data-structures-used)
- [Screenshots](#screenshots)
- [Getting Started](#getting-started)
- [Controls](#controls)
- [Game Modes](#game-modes)
- [Project Structure](#project-structure)
- [Build Options](#build-options)
- [Authors](#authors)
- [License](#license)

---

## What is Xonix?

Xonix is a classic arcade game where you control a marker on a grid. Move into unclaimed territory to draw a trail, then return to captured land to claim everything you enclosed. Enemies roam the empty space — if they touch your trail before you close it off, you lose a life.

**Goal:** Capture 80% or more of the board to win. Trap enemies inside your captured area to eliminate them.

The twist in this version: there's a full player ecosystem around the core gameplay. You can register an account, track stats, add friends, climb the leaderboard, join ranked matchmaking, and compete in tournament brackets — all powered by hand-written data structures (no STL containers for the core systems).

---

## Features

**Core Gameplay**
- Single player with 5 difficulty levels (Easy → Extreme)
- Local 2-player competitive mode on the same keyboard
- Flood-fill territory capture algorithm
- Freeze power-ups that temporarily stop all enemies
- Save/load system for resuming games later

**Player System**
- Registration and login with persistent user profiles
- Player stats tracking (wins, losses, total points, win streaks)
- Friend list with send/accept/reject request flow
- ELO-based skill rating starting at 1000
- 10+ customizable color themes stored in an AVL tree

**Competitive**
- Priority-queue matchmaking that pairs players by ELO and wait time
- If no opponent is found within 45 seconds, a bot match starts automatically
- Single-elimination tournament brackets supporting 2–64 players
- Real-time leaderboard rankings using a self-balancing AVL tree

**Technical**
- 1920×1080 HD resolution with automatic scaling for smaller displays
- Fullscreen support via `--fullscreen` or `-f` command-line flag
- Background music and sound effects (SFML Audio)
- Multi-path asset resolution (works whether you run from root or `build/`)
- CMake build system with SFML 2.x and 3.x compatibility

---

## Data Structures Used

Every major data structure from the course is implemented from scratch and used in a real context:

| Data Structure | File | What it does |
|---|---|---|
| Hash Table (chaining) | `PlayerMap.h` | O(1) user lookup during login and friend search |
| Dynamic Array | `PlayerArray.h` | Stores the registered player list, auto-resizes on growth |
| Singly Linked List | `FriendList.h` | Manages each player's friend list and pending requests |
| Doubly Linked List | `TileList.h` | Tracks tile coordinates during trail drawing and capture |
| Stack (LIFO) | `MoveHistory.h` | Undo/redo system storing up to 50 moves |
| Queue (FIFO) | `MatchQueue.h` | Basic matchmaking queue for player pairing |
| Min-Heap / Priority Queue | `MatchmakingHeap.h`, `ScoreHeap.h` | Skill-based matchmaking priority + top-10 leaderboard extraction |
| AVL Tree | `LeaderboardAVL.h`, `ThemeTree.h` | Self-balancing BST for ranked leaderboard and theme inventory |
| Binary Tree | `TournamentBracket.h` | Single-elimination tournament bracket structure |
| Deque | `GameStateDeque.h` | Game state timeline with branching (forward/backward navigation) |

**Key algorithms:** AVL rotations for O(log n) insert/delete, heap operations (heapify-up/down), DFS-based flood fill for territory capture, multi-criteria matchmaking (ELO + wait time + latency weighting).

---

## Screenshots

| Main Menu | Game Dashboard |
|---|---|
| ![Main Menu](screenshots/image.png) | ![Dashboard](screenshots/image-2.png) |

| Gameplay (Single Player) | Leaderboard |
|---|---|
| ![Gameplay](screenshots/image-3.png) | ![Leaderboard](screenshots/image-5.png) |

| Login Screen | Game Over |
|---|---|
| ![Login](screenshots/image-1.png) | ![Game Over](screenshots/image-6.png) |

---

## Getting Started

### Requirements

- A C++ compiler with C++11 support (GCC, Clang, or MSVC)
- CMake 3.10+
- SFML 2.x or 3.x installed ([download here](https://www.sfml-dev.org/download.php))

### Build and Run

```bash
git clone https://github.com/UsmanPrime/Xonix-Game.git
cd Xonix-Game
mkdir build && cd build
cmake ..
cmake --build .
```

The CMake script automatically copies the `images/` and `sounds/` folders into the build directory, so assets will be found regardless of where you run the executable from.

**Run the game:**
```bash
# Windowed mode (default)
./xonix          # Linux/macOS
xonix.exe        # Windows

# Fullscreen mode
./xonix --fullscreen
xonix.exe -f
```

### Manual Compilation (without CMake)

```bash
g++ -std=c++11 main.cpp Board.cpp Enemy.cpp Player.cpp Auth.cpp \
    GameEngine.cpp MatchQueue.cpp MenuManager.cpp GameState.cpp \
    -o xonix -lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio
```

### Platform-Specific SFML Setup

<details>
<summary>Windows</summary>

Download SFML from the official site, extract it, and either add it to your PATH or pass `-DSFML_DIR=C:/path/to/SFML/lib/cmake/SFML` to cmake.

</details>

<details>
<summary>Ubuntu / Debian</summary>

```bash
sudo apt-get install libsfml-dev cmake g++
```

</details>

<details>
<summary>Fedora</summary>

```bash
sudo dnf install SFML-devel cmake gcc-c++
```

</details>

<details>
<summary>Arch Linux</summary>

```bash
sudo pacman -S sfml cmake gcc
```

</details>

<details>
<summary>macOS (Homebrew)</summary>

```bash
brew install sfml cmake
```

</details>

---

## Controls

### Single Player
| Key | Action |
|---|---|
| Arrow Keys | Move player |
| Space | Activate freeze power-up |
| ESC | Pause / Return to menu |

### Multiplayer (Local 2-Player)
| Player | Movement | Power-Up |
|---|---|---|
| Player 1 | Arrow Keys | Space |
| Player 2 | W / A / S / D | Shift |

---

## Game Modes

**Single Player** — Pick a difficulty (1–5), capture territory, avoid enemies, beat your high score. Difficulty controls enemy speed and point multipliers:

| Level | Speed | Multiplier |
|---|---|---|
| Easy | Slow | 1× |
| Normal | Medium | 1.5× |
| Hard | Fast | 2× |
| Expert | Very Fast | 2.5× |
| Extreme | Maximum | 3× |

**Local Multiplayer** — Two players on the same keyboard compete for territory. Touching the other player's trail kills you. Game ends when one player runs out of lives.

**Matchmaking** — Join the queue and get paired with another player based on ELO rating. Uses a priority queue that factors in skill difference and wait time. If nobody else is in the queue, a bot match starts after 45 seconds.

**Tournament** — Single-elimination bracket system. Supports 2 to 64 players. Winners automatically advance through the binary tree bracket until a champion is crowned.

---

## Project Structure

```
Xonix-Game/
├── main.cpp                  # Entry point, window creation, resolution detection
├── CMakeLists.txt            # Build config (SFML 2.x/3.x compatible)
│
├── GameEngine.h/cpp          # Core game loop, rendering, collision detection
├── MenuManager.h/cpp         # All menu screens and UI (login, profile, matchmaking, etc.)
├── Board.h/cpp               # 25×40 tile grid, flood-fill capture logic
├── Player.h/cpp              # Player entity, controls, stats, ELO
├── Enemy.h/cpp               # Enemy AI movement and bounce logic
├── Auth.h/cpp                # Registration, login, password validation
├── GameState.h/cpp           # Save/load system (binary file format)
│
├── PlayerMap.h               # Hash table — O(1) user authentication
├── PlayerArray.h             # Dynamic array — player list storage
├── FriendList.h              # Singly linked list — friend management
├── TileList.h                # Doubly linked list — tile tracking
├── MoveHistory.h             # Stack — undo/redo (50 moves)
├── MatchQueue.h/cpp          # Queue — matchmaking queue
├── ScoreHeap.h               # Min-heap — top-10 leaderboard
├── MatchmakingHeap.h         # Priority queue — skill-based matching
├── LeaderboardAVL.h          # AVL tree — global rankings
├── ThemeTree.h               # AVL tree — theme inventory
├── TournamentBracket.h       # Binary tree — elimination brackets
├── TournamentManager.h       # Tournament orchestration logic
├── GameStateDeque.h          # Deque — state timeline with branching
│
├── images/                   # Textures (enemy sprite, game over graphic, tiles)
├── sounds/                   # Audio (background music, SFX)
└── screenshots/              # Screenshots used in this README
```

---

## Build Options

```bash
# Specify SFML location manually
cmake .. -DSFML_DIR=/path/to/SFML/lib/cmake/SFML

# Release build (optimized, no debug symbols)
cmake .. -DCMAKE_BUILD_TYPE=Release

# Debug build
cmake .. -DCMAKE_BUILD_TYPE=Debug
```

---

## File Formats

**User database** (`users.txt`) — pipe-delimited, one user per line:
```
username|password|email|nickname|playerID|registrationTime|score|totalPoints|wins|losses|eloRating|themeID|friends|requests
```

**Game saves** (`.sav`) — binary format storing player position, board state, enemy data, score, and captured tiles.

**Matchmaking queue** (`matchmaking_queue.txt`) — space-separated active queue entries:
```
username eloRating queueTimestamp
```

---

## Authors

- **Usman Ibrahim** — 24i-2038
- **Alishba Inam** — 24i-2036

FAST National University of Computer and Emerging Sciences

---

## License

This project was built for academic purposes as part of the Data Structures course (3rd Semester, BS Cyber Security). Feel free to use it as reference or learning material.

If you found this useful, a star would be appreciated.
