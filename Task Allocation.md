# Stage 1 Skeleton Development Task Allocation

## Goal of This Stage

The goal of this stage is to build a **minimum runnable skeleton** of the game before implementing the full systems.

By the end of this stage, the program should be able to:

- start successfully
- display a main menu
- start a new game
- initialize a basic game state
- print the current daily status
- run one in-game day
- check whether the game is over
- compile and run on the Linux/academy server

This stage follows a **top-down design** approach: first make the overall structure runnable, then gradually add detailed gameplay systems later.

---

## Stage Deliverable

At the end of this stage, the project should support the following simple flow:

1. Launch the program
2. Enter the main menu
3. Select **New Game**
4. Initialize the game state
5. Print **Day 1** status
6. Run one day
7. Check whether the game is over
8. Continue or terminate accordingly

Even if random events, exploration, save/load, and full difficulty settings are not yet implemented, this stage is considered successful as long as the skeleton is functional and compilable.

---

## Shared Function Prototypes for This Stage

All team members should follow these agreed function prototypes:

    int main();
    void runGame();
    void initNewGame(GameState &state);
    void printDailyStatus(const GameState &state);
    void runOneDay(GameState &state);
    bool checkGameOver(const GameState &state);

---

## Shared Basic Data Structures for This Stage

To avoid integration problems, the group should use the following minimal structures in this stage:

    struct Character {
        string name;
        bool alive;
        int hunger;
        int thirst;
        int health;
    };

    struct Inventory {
        int food;
        int water;
        int medicine;
        int tools;
    };

    struct GameState {
        int day;
        Inventory inventory;
        Character* team;
        int teamSize;
        bool gameOver;
    };

These structures may be extended in later stages.

---

## Task Allocation

### 1. Li Zhuofei (Felix-Li-0306)

**Main responsibility:** Program entry and overall control flow

**Functions:**
- `main`
- `runGame`

**Files mainly involved:**
- `main.cpp`
- `game.h`
- `game.cpp`

**Tasks:**
- implement the program entry `main()`
- initialize the random seed using `srand(time(NULL))`
- implement `runGame()` as the overall controller
- build a minimal main menu
- support at least:
  - New Game
  - Quit
- call other team members’ functions in the correct order
- act as the **integration owner** for this stage

**Expected result:**
- the program can start successfully
- the user can enter the main menu
- choosing **New Game** can continue into the game flow
- the program can exit cleanly

---

### 2. Gu Xiangyi (2529602)

**Main responsibility:** Initial game state construction

**Function:**
- `initNewGame`

**Files mainly involved:**
- `game.cpp`
- optionally prepare `player.h` draft if needed

**Tasks:**
- implement `initNewGame(GameState &state)`
- initialize the basic fields of `GameState`
- set initial values such as:
  - `day = 1`
  - initial food/water
  - initial character status
  - `gameOver = false`
- initialize the initial team using dynamic memory
- recommended first-stage setup:
  - `teamSize = 3`
  - `team = new Character[teamSize]`
- assign each initial character a name and basic stats

**Expected result:**
- after calling `initNewGame()`, the whole `GameState` contains valid initial values
- no important field is left uninitialized
- the team is successfully created for later use

---

### 3. Wang Yujin (Eugenia-wyj)

**Main responsibility:** Status display and debugging output

**Function:**
- `printDailyStatus`

**Files mainly involved:**
- `game.cpp`
- if needed, optionally prepare printing helpers later in `player.cpp`

**Tasks:**
- implement `printDailyStatus(const GameState &state)`
- print the following information clearly:
  - current day number
  - food / water / medicine / tools
  - each character’s name and state
- make the output readable enough for later debugging
- keep the function focused only on displaying information

**Expected result:**
- after the game is initialized, calling `printDailyStatus()` shows the complete current state
- the output is clear enough for the whole group to inspect game progress
- this function can serve as a debugging window in later stages

---

### 4. Chen Yilin (lisasa10)

**Main responsibility:** One-day progression logic

**Function:**
- `runOneDay`

**Files mainly involved:**
- `game.cpp`

**Tasks:**
- implement the first minimal version of `runOneDay(GameState &state)`
- for this stage, keep the logic simple:
  1. print the current daily status
  2. decrease some food and water
  3. update `day += 1`
  4. update basic character conditions such as hunger, thirst, or health
- do **not** include full random events or exploration yet
- focus only on making “one day passes” work correctly

**Expected result:**
- each call to `runOneDay()` advances the day counter
- inventory changes after one day
- character status changes after one day
- the function works as the first version of the daily loop

---

### 5. Zhao Yiwei (Meditator Wayne)

**Main responsibility:** Game termination check and first compilation support

**Function:**
- `checkGameOver`

**Extra responsibility:**
- first-stage compilation and integration support
- initial `Makefile`

**Files mainly involved:**
- `game.cpp`
- `Makefile`

**Tasks:**
- implement `checkGameOver(const GameState &state)`
- in this stage, only implement simple ending conditions, for example:
  - food below zero
  - water below zero
  - all characters dead
  - or a temporary test target day such as day > 3
- prepare an initial `Makefile`
- help the team verify that the project can compile and run on Linux
- support first-round integration with the main control flow

**Expected result:**
- `checkGameOver()` can correctly return `true` or `false`
- `runGame()` can stop the loop based on this function
- the repository contains an initial working `Makefile`
- the program can be compiled using `make`

---

## Ownership Summary for This Stage

| Member | Main ownership in this stage |
|---|---|
| Li Zhuofei | `main.cpp`, `main`, `runGame`, overall integration |
| Gu Xiangyi | `initNewGame`, initial `GameState` / `Character` / `Inventory` setup |
| Wang Yujin | `printDailyStatus` |
| Chen Yilin | `runOneDay` |
| Zhao Yiwei | `checkGameOver`, `Makefile`, first-round compilation support |

---

## Integration Notes

To reduce merge conflicts during this stage, the group should follow these rules:

- `main.cpp` should mainly be handled by **Li Zhuofei**
- if multiple people need to edit `game.cpp`, they should coordinate clearly before pushing
- `Makefile` should mainly be handled by **Zhao Yiwei**
- everyone should follow the same function prototypes and shared data structures
- avoid changing the shared structure names without group agreement

---

## Minimum Success Standard for This Stage

This stage is successful if the group can demonstrate the following:

- the project compiles successfully on Linux
- the executable starts correctly
- the user can choose **New Game**
- a valid initial game state is created
- the current daily status can be printed
- one day can be executed
- the program can determine whether the game should stop

---

## Notes for Later Stages

This stage is only the skeleton stage.

The following features are intentionally postponed to later stages:

- random event system
- exploration system
- save/load system
- full difficulty selection
- multiple endings
- hidden score system
- richer terminal UI

The purpose of this stage is to make sure the **core program flow is alive first** before implementing more detailed modules.

---

## Suggested Next Step After This Stage

Once this skeleton is working, the next development stage should gradually add:

1. player module refinement
2. difficulty/config module
3. random event system
4. exploration system
5. save/load system
6. final integration and polish

This will make the implementation process much safer and easier to debug.
