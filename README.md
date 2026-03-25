# **Shelter Seconds**

## Team Members
- Li Zhuofei(Felix-Li-0306): 3036481468
- Gu Xiangyi(2529602): 3036481248
- Wang Yujin(Eugenia-wyj): 3036481999
- Chen Yilin(lisasa10): 3036482929
- Zhao Yiwei(Meditator Wayne): 3036483090

## Game Overview
**Shelter Seconds** is an original text-based post-apocalyptic survival game inspired by the resource-management tension of games like *60 Seconds*, but implemented with our own mechanics and structure.

The game is played entirely in the Linux terminal.  
Players first go through a time-limited scavenging phase to gather initial resources and rescue family members. After that, they enter the shelter survival phase, where they must manage food, water, health, and exploration decisions while responding to random events. The game ends with different endings and a final hidden score summary.

---

## Core Gameplay Loop

### Phase 1: Timed Scavenging
At the beginning of the game, the player has limited time to collect starting resources.

- The player chooses from a list of locations.
- Travelling to a location consumes time.
- Collecting items also consumes time.
- Total time loss is the combination of:
  - natural thinking time taken by the player to respond
  - fixed action cost for the selected move
- When time runs out, the player enters the shelter phase with the collected items and rescued characters.

This phase is designed to create urgency without requiring 3D movement or WASD control.

### Phase 2: Shelter Survival
This is the main part of the game.

Each day / turn, the player must:
- manage food and water
- monitor each character’s health and survival condition
- respond to random events
- decide whether to send someone out to explore

The survival phase is divided into **early**, **middle**, and **late** stages so that event pools can change over time and gameplay does not become too repetitive.

### Phase 3: Ending and Score Summary
The game ends when the player either fails to survive or reaches a successful ending condition.

Possible outcomes include:
- bad ending(s): direct survival failure
- normal ending(s): partial success
- good ending(s): achieved by meeting specific survival goals
- easter egg ending(s): triggered by special event chains

A hidden scoring system is used to summarize the player’s overall performance at the end.

---

## Main Features

### 1. Timed Resource Collection
- Menu-based location selection
- Time cost for both movement and item collection
- Hybrid timer system:
  - natural elapsed time while the player is thinking
  - additional fixed in-game action cost

### 2. Character System
The game includes **2–3 characters** to keep the implementation manageable while preserving strategic choice.

Each character may have:
- alive / dead status
- hunger / thirst condition
- health status
- optional trait for exploration or survival

### 3. Resource Management
Core resources are kept simple and practical, such as:
- food
- water
- medicine
- tools
- radio
- special items

This keeps the game easy to implement while still supporting meaningful decisions.

### 4. Random Event System
The game includes random events with lightweight text and system-driven outcomes instead of heavy story writing.

Event categories:
- shelter internal events
- shelter external events
- exploration events

Event formats may include:
- direct result events
- two-choice / three-choice events
- conditional events triggered by inventory, stage, or character status

### 5. Exploration System
At certain intervals, the player can choose whether to explore outside.

The player may decide:
- whether to explore
- who to send
- where to explore

Exploration may lead to:
- resource gain
- injury
- no result
- special item discovery
- hidden event chain triggers

### 6. Multiple Difficulty Levels
The game will support multiple difficulty levels:

- **Easy**
  - more starting time
  - more starting resources
  - lower event pressure
  - safer exploration

- **Normal**
  - standard balance

- **Hard**
  - less starting time
  - fewer starting resources
  - harsher event outcomes
  - stricter survival conditions

### 7. Save / Load System
The player can save and load progress through file input / output.

Saved data may include:
- current day
- current game stage
- resource counts
- character states
- score-related progress
- triggered event flags

### 8. Multiple Endings
The game includes:
- failure ending(s)
- successful ending(s)
- hidden easter egg ending(s)

---

## Non-standard Libraries

Currently, we plan to use **standard C++ libraries only**.
At the current stage, no external library requiring grader-side installation is planned.

---

### Execution

```bash
./shelter_seconds
```

### Platform
This project is designed to run in:
- Linux terminal
- SSH-accessed console environment

---

## Planned File Structure

```text
project/
├── Makefile
├── README.md
├── main.cpp
├── game.h
├── game.cpp
├── player.h
├── player.cpp
├── event.h
├── event.cpp
├── exploration.h
├── exploration.cpp
├── save.h
├── save.cpp
├── config.h
├── config.cpp
└── saves/
```

---

## Current Scope Control
To keep the project practical and stable, we intentionally avoid:
- 3D or graphical interfaces
- WASD real-time movement
- large maps
- overly complex battle systems
- heavy story-writing for random events
- too many characters or resource types

Instead, we focus on:
- a clear gameplay loop
- manageable implementation difficulty
- stable terminal interaction
- good modular code structure
- meaningful random events and choices

---

## Development Notes
This project is designed with both **playability** and **feasibility** in mind.

Our priorities are:
1. complete a stable playable version first
2. satisfy all required coding elements
3. keep the code modular and readable
4. leave room for optional bonus content such as hidden endings or special event chains

---

## Future Possible Extensions
If time allows, we may add:
- more event chains
- character traits
- more special items
- richer ending conditions
- event history log
- better terminal UI formatting
