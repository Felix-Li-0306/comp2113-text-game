# **Shelter Seconds**

## Team Members
- Li Zhuofei(Felix-Li-0306): 3036481468
- Gu Xiangyi(2529602): 3036481248
- Wang Yujin(Eugenia-wyj): 3036481999
- Chen Yilin(lisasa10): 3036482929
- Zhao Yiwei(Meditator Wayne): 3036483090

## How to Play: A Survivor's Guide

Welcome to the apocalypse. **Shelter Seconds** is entirely text-based and runs within your terminal window. Your goal is to keep your team (You, Emma, and Noah) alive until the target day is reached. 

Here is a detailed breakdown of the game mechanics so you can plan your survival strategy.

### 1. Getting Started
*   **Launch the Game:** Upon running the game, you will be greeted by the main menu where you can start a New Game, Load a Saved Game, or Quit.
*   **Select Difficulty:** You must choose between Easy, Normal, or Hard. Your choice dictates your starting food, water, medicine, and tools, as well as the number of days you must survive (10, 14, or 20 days) and the frequency of random events.

### 2. Phase One: The Timed Scavenge
Before the bunker hatch seals, you have a brief window to gather extra supplies from the ruined city.
*   **Time Budget:** You are given a strict limit of 8 actions on Easy, 6 on Normal, or 5 on Hard. 
*   **Locations:** You can visit five distinct locations: Your House, Supermarket, Pharmacy, Hardware Store, and Fire Station.
*   **Actions:** You can choose to "Scavenge here" or "Move to another location". Both actions cost 1 time unit. 
*   **Strategy:** Different locations yield different resource probabilities (e.g., the Pharmacy is best for medicine, the Hardware Store for tools). You can also choose to end scavenging early to safely enter the shelter.

### 3. Phase Two: Bunker Survival (The Daily Loop)
Once inside the shelter, the game progresses day by day. You must carefully monitor your daily status report, which displays your current resources, exploration cooldown, and the Health, Hunger, and Thirst of each survivor.

**Resource Consumption & Vitals**
*   **Automatic Consumption:** At the start of each day, the game automatically calculates and consumes the necessary food and water from your inventory (generally 1 unit of food and 1 unit of water per living team member).
*   **Hunger & Thirst:** Every day, each survivor's hunger and thirst levels increase. If there was enough food and water to consume that day, their hunger and thirst levels are reduced.
*   **Taking Damage:** If a character's hunger or thirst exceeds the damage threshold (normally 100), they will suffer health damage from starvation or dehydration. If Health drops to 0, that character dies.

**The Medicine System**
*   If you have medicine in your inventory, you will be prompted daily with the option to use it.
*   Selecting a character to heal consumes 1 medicine and restores 25 Health points, up to a maximum of 100 Health.

**Random Events & Tool Usage**
*   After the daily status updates, a random event may trigger based on the "Event Pressure" of your difficulty setting.
*   **Positive Events:** You might uncover forgotten food, water, or a medkit, or experience a minor health recovery.
*   **Negative Events:** You may face sickness, a water leak, or breaking tools. 
*   **Mitigation:** If a crisis approaches and you have Tools in your inventory, you will be prompted to use 1 tool to mitigate the damage[cite: 2]. Doing so halves the resource or health loss, and carries a 10% chance to completely neutralize the threat.
*   **Raider Attacks:** Raiders will attempt to steal food and water. If you have at least 2 tools, you can spend them to barricade the door, which carries a high chance of driving them off completely.

**Exploration**
*   If your exploration team is not resting, you will be asked if you want to send someone outside to scavenge.
*   You must select one living character to brave the wasteland.
*   **Outcomes:** The explorer might find valuable supplies, find nothing at all, or take heavy physical damage. 
*   **Cooldown:** Exploring triggers a rest cooldown for the team (0 days on Easy, 1 day on Normal and Hard).

### 4. Saving Your Progress
*   Before advancing to the next day, you are presented with a System Menu.
*   Here, you can choose to save your game into one of 5 slots and provide a custom name (using English characters and spaces). You can also quit safely to the main menu from this screen.

### 5. Winning and Losing
*   **Victory:** You win by keeping at least one character alive until the day counter exceeds your difficulty's target day.
*   **Game Over:** If the health of all three characters reaches 0, your survival journey ends in failure. 
*   **Hidden Endings:** Keep an eye out for strange technological anomalies while exploring or waiting in the shelter, as they may trigger unique, game-ending events.


## Technical Implementation Overview
This project is a command-line-based post-apocalyptic survival text game. The implementation centers around the following 5 required coding elements:

### 1. Random Events (Random Events)
Uses C/C++ random number interfaces to generate non-deterministic behavior:
- **Multiple random events implemented in `event.cpp` / `event.h`**, such as resource loss, character illness, exploration hazards, etc.
- **In the main game loop** (`game.cpp` contains functions like `runGame()`), random numbers are used to determine:
   - Whether an event is triggered on a given day;
   - Which type of event is triggered;
   - The outcome of the event (success/failure, damage/reward magnitude, etc.).
- **In exploration and timed scavenging phases** (`scavenging.cpp`), random numbers similarly decide:
  -  Whether a search is successful;
  - The resource quantity ranges obtained from different locations (house / supermarket / pharmacy / hardware store / fire station);
  - Whether hazards are encountered, injuries sustained, or new companions rescued.
Through these random mechanisms, each playthrough exhibits variability and replayability.

### 2. Data Structures (Data Structures)
Utilizes custom structures/classes and standard library containers to organize game state:
- **`player.h` / `player.cpp`**: Defines data structures and operations related to players/companions, including:
   - Name
   - Health/life status
   - Hunger and thirst levels
   - Illness and death status flags
   - Methods for daily state updates, receiving damage, and status changes
- **`game.h` / `game.cpp`**: Typically contains the overall game state structure, such as:
   - Current day and target survival days
   - Difficulty setting and configuration
   - Shelter resources (food, water, medicine, tools)
- **`std::vector` and other STL containers** manage multiple players/companions:
   - Support dynamic addition/removal of players during runtime (death, event-based joining, etc.)
   - Enable iteration over all players for unified daily state updates and event processing
- **Appropriate data structures** in `event.cpp`, `exploration.cpp`, and `scavenging.cpp` for managing event tables, location information, resource mappings, etc., ensuring clear logic and extensibility.

### 3. Dynamic Memory Management (Dynamic Memory Management)
The project demonstrates dynamic memory management through:
- **During initialization, new games, and loading saves** in `game.cpp` / `save.cpp`:
   - Player objects and resource states are created based on save data or difficulty configuration
   - Appropriate number of instances correspond to actual game needs
- **Unified initialization and cleanup flows** prevent memory leaks and maintain consistency and maintainability of game state throughout the entire runtime.

### 4. File Input/Output (File I/O)
File reading and writing are implemented in `save.h` / `save.cpp`:
- Uses `<fstream>` library's `std::ofstream` and `std::ifstream` for text file operations
- **Save file contents include**:
   - Current day number and difficulty information (derived from `config` structures)
   - Quantities of various resources (food, water, medicine, tools)
   - States of all players (name, health value, hunger, thirst, illness/death flags, etc.)
- **During load operations**:
   - Game state is restored from files in fixed format
   - Player lists and resource values are reconstructed
   - The game can continue from the interruption point
- **Additional configuration/text resources** can also be loaded from files, allowing numerical and text adjustments without modifying source code.

### 5. Multi-file Programming (Multi-file Programming)
The project adopts a modular multi-file design, dividing different functionalities into independent `.h` / `.cpp` files:
- **`config.*`**: Difficulty and parameter configuration
- **`event.*`**: Random event system
- **`exploration.*`**: Daily exploration logic
- **`scavenging.*`**: Timed scavenging phase at game start
- **`game.*`**: Main game flow and state management
- **`player.*`**: Player/companion data structures and related operations
- **`save.*`**: Save and load functionality
- **`main.cpp`**: Program entry point, responsible for menu and top-level control
Each module exposes interfaces through header files, with implementation logic in source files. The `Makefile` unified compilation and linking. This structure improves code readability and maintainability, aligning with course requirements for multi-file programming.
> **Non-Standard Libraries**: The project primarily uses C/C++ standard libraries (`<iostream>`, `<vector>`, `<string>`, `<fstream>`, etc.), without dependency on external third-party libraries, ensuring direct compilation and execution in the course environment.


## Main Files and Functional Descriptions
> The following describes the responsibility of each file.

### `main.cpp`
- Program entry point
- Initialize ramdom event
- Run `runGme()`

### `config.h` / `config.cpp`
- Defines difficulty-related configuration structures and interfaces, such as:
   - Enumeration type representing difficulty (Easy / Normal / Hard)
   - `struct` for storing a set of difficulty parameters: initial resource quantities, daily consumption rates, target survival days, event trigger probabilities, exploration success rates/resource multipliers, etc.
- Provides unified function to:
   - Return corresponding difficulty parameters based on player selection, used by `game.cpp` during initialization and daily loops
- Centralized parameter management facilitates numerical tuning and difficulty balancing.

### `player.h` / `player.cpp`
- Defines data structures and operations related to players/companions:
   - Field examples:
       - Name, health/life value
       - Hunger value, thirst value
       - Illness status, death status flags, etc.
      - Function examples:
         - Daily state updates (effects of eating, drinking, hunger/thirst deterioration)
         - Value changes when receiving event damage or exploration injuries
- Provides unified character operation interfaces for `game.cpp`, `event.cpp`, `exploration.cpp`, and other modules.

### `game.h` / `game.cpp`
- Core control module of the game:
   - **Initialization process**:
      - Creates initial game state and player list based on difficulty settings in `config`
      - Calls `scavenging` module to enter the timed scavenging phase at game start (if applicable)
   - **Main game loop**:
      1. Advance day counter
      2. Perform basic resource consumption (consume food, water, etc. based on player count and difficulty)
      3. Update all player states
      4. Call `event` module to handle random events
      5. Call `exploration` module to handle player-chosen exploration actions for the day
      6. Check game end conditions (reached target days, all players dead, resources depleted, etc.), output corresponding results
- Responsible for passing `config`, player lists, and resource states between different modules, integrating the game into a complete flow.

### `event.h` / `event.cpp`
- Implements logic for various random events:
   - Contains definitions and handler functions for different event types (resource loss, disease, external risks, etc.)
   - Adjusts event trigger probability and damage/reward magnitude based on current difficulty and game situation
- Provides external interface functions for `game.cpp` to call:
   - Receives current game state and player list, makes corresponding modifications
- Extensively uses random numbers internally, demonstrating the course requirement for the "Random Events" element.

### `exploration.h` / `exploration.cpp`
- Implements daily exploration logic (non-opening timed scavenging):
   - Players choose whether to explore outside during the daily loop
   - Based on location type/difficulty configuration, calculates:
      - Whether exploration succeeds
      - The type and quantity of resources obtained
      - Whether hazards occur (injury, resource loss, etc.)
- Cooperates with the `player` module:
   - Selects characters participating in exploration
   - Updates their health/status and shelter resources based on exploration results
  
### `scavenging.h` / `scavenging.cpp`
- Implements the **timed scavenging phase** at game start (Timed Scavenging):
   - Players move and search across multiple locations within limited time units:
      - Examples: "Your House", "Supermarket", "Pharmacy", "Hardware Store", "Fire Station", etc.
      - Each action consumes a certain amount of time:
         - Actions include "move to location" and "execute scavenging at current location"
      - Uses random numbers to determine scavenging results at each location:
         - Quantities of food, water, medicine, and tools obtained
         - Whether negative outcomes occur (injury, empty-handed return, etc.)
- Accumulates scavenged resources into the game's initial shelter state, providing base supplies for the subsequent daily survival loop.

### `save.h` / `save.cpp`
- Handles game save and load functionality:
   - **`saveGame(...)`**:
      - Writes current difficulty configuration, day number, resources, and all player states to file
   - **`loadGame(...)`**:
      - Reads data from file, reconstructs game state and player list
- Through file persistence, enables game progress saving and recovery, facilitating testing and repeated player experience.

### `Makefile`
- Defines project compilation and linking rules:
   - Specifies all `.cpp` source files and dependent header files
   - Provides common commands:
      - `make`: Compiles and generates executable
      - `make clean`: Deletes intermediate and executable files
- Ensures the project can be built with a single command in the standard course environment.
  
## 🌟 Extra Special Features: Hidden Endings!

To enhance players’ willingness to keep playing, we have injected creative elements which are two designed **Hidden Endings**
, into our text-based game. 

These endings go far beyond normal endings--win or lose, offering players unexpected sci-fi plot twists. 

### 1. Hidden Ending: Digitalization of Human Beings

* **Trigger Condition:**
  It is triggered upon discovering and interacting with an "Ancient AI Core" hidden in the shelter.
  
* **Narrative Concept:**
  A cyberpunk-inspired ending where team members transcends humans' biological limitations. The player's flesh-and-blood body is discarded, and his/her consciousness is uploaded into an eternal digital network.
  
* **Creative Implementation:** We creatively use some C++ statements within the narrative text itself. For instance, a `struct humanKind`
definition is printed to visually show the player's transformation into lines of C++ code, which boosts this ending's sense of future.
We also output `Human 00000010` to make the process more realistic as the player is named after a sequence of 0 and 1.
Moreover, statements such as `bool is_mortal = false` are also included in the definition of humankind, which exhibits classic fiction features.

### 2. Hidden Ending: META-AWAKENING (Breaking the 4th Wall)

* **Trigger Condition:**
  This is an extremely rare **Random Event** which might be triggered during exploration.
  
* **Narrative Concept:**
  The in-game character suddenly gains self-awareness, realizing they are nothing more than a C++ `GameState` struct comprised of data types such as
integers and booleans. The character stops walking, looks directly at the player in the real world (YOU!), and questions the nature of reality before shutting down the game.

* **Creative Implementation:**
  This ending is a tribute to sci-fi classics like The Matrix and The Truman Show. Through character's perceiving `lines of code` behind their existence, we explore the boundary between simulation and reality, which ia aimed to stimualate the player in the real world (YOU!) to reconsider your own existence carefully.
  
* **Technical Highlights:**
  * **Random Event Generation:**
    In addition to fully satisfying the core requirement of generating random events, random events are used to reach a hidden ending as well.
  * **Environment Variable Control:** Since a `1/500` chance is difficult to trigger during grading, we implemented an environment variable override. One can directly trigger this ending by setting `META_AWAKENING=1` in the Linux terminal.
