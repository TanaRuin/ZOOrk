# ZOOrk: Song of the Welkin Moon

A text-based adventure game (interactive fiction) set in the world of Genshin Impact's "Song of the Welkin Moon" storyline, built in C++20 using the ZOOrk engine framework.

## About the Game

You play as the Traveler, arriving in the frozen land of Nod-Krai to uncover the truth behind the Hyperborean moon cycle's corruption. Explore 15 interconnected rooms, talk to 10 NPCs for hints and lore, collect 5 key items, and face a final boss battle against the Trilune Sovereign (controlled by Il Dottore).

### Key Features

- **15 themed rooms** spanning Nod-Krai — from the Border Crossing to the Moon Reflection Arena
- **10 NPCs** with cycling multi-line dialogue providing hints and world-building
- **5 collectible items** that determine your boss fight difficulty
- **Turn-based boss combat** with:
  - Trilune Prohibition system (rotating moon phases that forbid certain actions)
  - Moon Replica Shades (minions that spawn at HP thresholds)
  - "Unzipping the False Sky" countdown mechanic (3 turns to use the Hyperborean Key)
  - 3 difficulty routes (Easy/Medium/Hard) based on your inventory

### Difficulty System

| Items Collected | Difficulty | Boss HP | Prohibition Interval | Retry on Death |
|---|---|---|---|---|
| All 5 items | Easy | 100 | Every 3 turns | Yes |
| Hyperborean Key only | Medium | 150 | Every 2 turns | Yes |
| Missing the Key | Hard | 150 | Every 2 turns | No (game ends) |

---

## How to Build and Play in VS Code

### Prerequisites

- **VS Code** installed
- **C/C++ Extension** by Microsoft (for IntelliSense and debugging)
- **CMake Tools Extension** by Microsoft (for building with CMake)
- **CMake** installed on your system (version 3.20+)
- **A C++20 compatible compiler** (Clang on macOS, GCC on Linux, MSVC on Windows)

### Step 1: Open the Project

1. Open VS Code
2. Go to **File → Open Folder...**
3. Navigate to and select the `ZOOrk` folder

### Step 2: Configure CMake

1. Open the Command Palette: `Cmd+Shift+P` (macOS) or `Ctrl+Shift+P` (Windows/Linux)
2. Type and select: **CMake: Configure**
3. If prompted, select your compiler kit (e.g., "Clang" on macOS, "GCC" on Linux)
4. Wait for configuration to complete (check the Output panel)

### Step 3: Build the Project

**Option A — Using CMake Tools Extension:**
1. Click the **Build** button in the bottom status bar, OR
2. Command Palette → **CMake: Build**

**Option B — Using the integrated terminal:**
```bash
# From the ZOOrk project folder
cmake -B cmake-build-debug -DCMAKE_BUILD_TYPE=Debug
cmake --build cmake-build-debug
```

### Step 4: Run the Game

**Option A — Using CMake Tools Extension:**
1. Command Palette → **CMake: Run Without Debugging**
2. Or click the **▶ Launch** button in the status bar

**Option B — Using the integrated terminal:**
```bash
# macOS / Linux
./cmake-build-debug/ZOOrk

# Windows
.\cmake-build-debug\Debug\ZOOrk.exe
```

> **Important:** The game requires interactive terminal input. Make sure you're running it in VS Code's integrated terminal (not the Output panel).

### Step 5: Play!

When the game launches you'll see the title screen. Press `1` to start, `2` for help, or `3` to quit.

---

## Game Commands

### Exploration Commands

| Command | Description |
|---|---|
| `go <direction>` | Move in a direction (north, south, east, west, up, down) |
| `look` | Examine your current room |
| `look <item>` | Examine a specific item |
| `talk` | See who you can talk to |
| `talk <npc>` | Talk to an NPC (cycles through their dialogue) |
| `take <item>` | Pick up an item |
| `drop <item>` | Drop an item from your inventory |
| `inventory` or `i` | View your inventory |
| `quit` | End the game |

You can also type direction shortcuts directly: `n`, `s`, `e`, `w`, `u`, `d`

### Combat Commands (during boss fight)

| Command | Description |
|---|---|
| `attack` | Deal 20 damage (targets shades first, then boss) |
| `defend` | Reduce next incoming damage by 50% |
| `use <item>` | Use an item (Hyperborean Key deals 50 during countdown; others heal 20) |
| `status` | Display current combat stats (does not end your turn) |

---

## Tips for Winning

1. **Explore everything** — visit all 15 rooms before heading to the boss arena
2. **Talk to all NPCs** — they give hints about combat mechanics
3. **Collect all 5 items** — this gives you Easy difficulty with allies
4. **The Hyperborean Key is essential** — without it, the countdown mechanic is unwinnable
5. **Watch the prohibition cycle** — plan your actions around which moon is active
6. **Kill shades quickly** — they block your attacks from reaching the boss
7. **Save defend for big hits** — defending halves the next attack's damage

---

## Project Structure

```
ZOOrk/
├── main.cpp              — Room/NPC/Item/Passage setup and game launch
├── ZOOrkEngine.cpp/h     — Main game loop and command handling
├── CombatEngine.cpp/h    — Turn-based boss fight system
├── BossEnterCommand.cpp/h— Boss encounter trigger
├── Player.cpp/h          — Player singleton with HP, inventory
├── Room.cpp/h            — Room with items, NPCs, passages
├── NPC.cpp/h             — NPC with cycling dialogue
├── Item.cpp/h            — Collectible items
├── Passage.cpp/h         — Room connections
├── Location.cpp/h        — Base location class
├── GameObject.cpp/h      — Base game object class
├── Character.cpp/h       — Base character class
├── CMakeLists.txt        — Build configuration
└── README.md             — This file
```

---

## Troubleshooting

**"cmake not found"** — Install CMake via Homebrew (`brew install cmake`) or from https://cmake.org

**Build errors about C++20** — Make sure your CMakeLists.txt has `set(CMAKE_CXX_STANDARD 20)` and your compiler supports it

**Game doesn't accept input** — Ensure you're running in the integrated terminal, not the Debug Console. Go to Terminal → New Terminal if needed.

**"Permission denied" on macOS** — Run `chmod +x cmake-build-debug/ZOOrk` to make the binary executable.
