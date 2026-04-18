#include "game.h"
#include "config.h"
#include "event.h"
#include "exploration.h"
#include "player.h"

#include <iostream>
#include <limits>

using namespace std;

static const char* getDifficultyName(int difficulty) {
    if (difficulty == 1) return "Easy";
    if (difficulty == 3) return "Hard";
    return "Normal";
}

static void waitForContinue() {
    cout << "\nPress Enter to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

static void printFinalSummary(const GameState& state) {
    int survivors = 0;
    for (int i = 0; i < state.teamSize; ++i) {
        if (state.team[i].alive) {
            survivors++;
        }
    }

    const bool victory = survivors > 0 && state.day > state.targetday;

    cout << "\n========== Final Summary ==========\n";
    cout << (victory ? "Outcome: Victory\n" : "Outcome: Failure\n");
    cout << "Days Reached: " << (state.day - 1) << " / " << state.targetday << "\n";
    cout << "Survivors: " << survivors << " / " << state.teamSize << "\n";
    cout << "Food: " << state.inventory.food << "\n";
    cout << "Water: " << state.inventory.water << "\n";
    cout << "Medicine: " << state.inventory.medicine << "\n";
    cout << "Tools: " << state.inventory.tools << "\n";
    cout << "===================================\n";
}

// Stage 1 skeleton requirements:
// - show a main menu
// - support New Game and Quit
// - initialize a basic GameState
// - print daily status
// - run one in-game day
// - check whether the game should stop



void initNewGame(GameState& state) {
    // Gu Xiangyi:
    // initialize GameState, inventory, team, and gameOver

    const DifficultyConfig config = getDifficultyConfig(state.difficulty);

    // Initialize Game State：
    state.day = 1;
    state.gameOver = false;
    state.targetday = config.dayTarget;
    state.eventPressure = config.eventPressure;
    state.exploreCooldown = 0;

    // Initialize Inventory：
    state.inventory.food = config.startFood;
    state.inventory.water = config.startWater;
    state.inventory.medicine = config.startMedicine;
    state.inventory.tools = config.startTools;
    // The current resource allocation is tied to the selected difficulty

    // During the Timed Scavenging phase, change to initial 0 resources; and add backpack resources through exploration events.
    
    // Initialize Team：
    state.teamSize = 3;
    try {
        state.team = new Character[state.teamSize]; //teamSize:Dynamic memory allocation
    } catch (const std::bad_alloc& e) {
        cerr << "Memory allocation failed: " << e.what() << endl; // Handle memory allocation failure after memory allocation
        state.gameOver = true;
        return;
    }
    // Currently writing teamSize=3 as a temporary setting;
    // During the exploration phase (Timed Scavenging), change it to start with only the player; and add other members through exploration event
    
    // Character1: You
    state.team[0].name = "You";
    state.team[0].alive = true;
    state.team[0].hunger = 30;
    state.team[0].thirst = 30;
    state.team[0].health = 100;
    
    // Character2: Spouse
    state.team[1].name = "Spouse";
    state.team[1].alive = true;
    state.team[1].hunger = 40;
    state.team[1].thirst = 40;
    state.team[1].health = 90;
    
    // Character3: Child
    state.team[2].name = "Child";
    state.team[2].alive = true;
    state.team[2].hunger = 50;
    state.team[2].thirst = 50;
    state.team[2].health = 80;
}

void printDailyStatus(const GameState& state) {
    // Wang Yujin:
    // This function prints the current game status for the player.
    // It only displays information and DOES NOT modify the GameState.
    // The parameter is passed as const reference to avoid copying
    // and to ensure the function cannot accidentally change the data.

    cout << "\n========================================\n";
    cout << "Day " << state.day << " Status\n";   // show current in-game day
    cout << "Difficulty: " << getDifficultyName(state.difficulty) << "\n";
    cout << "========================================\n";

    // ----- Inventory Section -----
    // Display the current amount of resources in the shelter.
    cout << "Resources:\n";
    cout << "Food: " << state.inventory.food << "\n";
    cout << "Water: " << state.inventory.water << "\n";
    cout << "Medicine: " << state.inventory.medicine << "\n";
    cout << "Tools: " << state.inventory.tools << "\n";
    cout << "Explore Cooldown: " << state.exploreCooldown << "\n";

    cout << "\nTeam Status:\n";

    // ----- Character Status Section -----
    // Iterate through the team array and print the status of each character.
    // teamSize tells us how many characters currently exist in the team.
    for (int i = 0; i < state.teamSize; ++i) {

        // Use a reference for readability
        const Character& c = state.team[i];

        cout << "----------------------------------------\n";
        cout << "Name: " << c.name << "\n";

        // Show whether the character is alive
        cout << "Status: " << (c.alive ? "Alive" : "Dead") << "\n";

        // Print survival indicators
        cout << "Health: " << c.health << "\n";
        cout << "Hunger: " << c.hunger << "\n";
        cout << "Thirst: " << c.thirst << "\n";
    }

    // Footer line for better readability in terminal output
    cout << "========================================\n";
}

void runOneDay(GameState& state) {
    if (!isAnyoneAlive(state)) {
        state.gameOver = true;
        return;
    }

    updateCharactersDaily(state);

    if (!isAnyoneAlive(state)) {
        state.gameOver = true;
        return;
    }

    state.day++;
}

bool checkGameOver(const GameState& state) {
    // Zhao Yiwei:
    // a threshold validation which is intended to check whether the game is over or not
    // The first approach is realized by implementing several checks on characters' related variables
    // such as 'alive','hunger','thirst' and 'health'
    if (!isAnyoneAlive(state)) 
        return true;
    // Another approach involved to check the game status is to have a target day
    // The current campaign target is 15 days and is set by the selected difficulty
    if (state.day > state.targetday)
        return true;

    return false;
}

void cleanupGame(GameState& state) {
    // shared cleanup:
    // release dynamic memory before leaving a game session
    delete[] state.team;
    state.team = nullptr;
    state.teamSize = 0;
}

void runGame() {
    // Li Zhuofei:
    // build the main menu and overall control flow

    bool running = true; // main loop control variable
    // Main menu loop
    while (running) {
        // ==== Main Menu ====
        cout << "\n========== Shelter Seconds ==========\n";
        cout << "1. New Game\n";
        cout << "2. Quit\n";
        cout << "Select an option: ";

        int choice;
        if (!(cin >> choice)) {
            cin.clear(); // clear error state
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // discard invalid input
            continue;
        }

        if (choice == 1) {
            // Initialize a new game state
            GameState state{};
            state.team = nullptr; // or NULL ?
            state.teamSize = 0; // 0 characters at the start
            state.gameOver = false; // game is not over at the start
            state.difficulty = 2;

            chooseDifficulty(state);

            // Initialize a new game
            initNewGame(state);
            cout << "\nA new game has started.\n";

            // Main game loop
            // Each iteration represents one day in the game
            while (!state.gameOver) {
                printDailyStatus(state); // show the current day, inventory, and character status
                runOneDay(state); // progress the game by one day

                if (state.gameOver || checkGameOver(state)) {
                    state.gameOver = true;
                    break;
                }

                triggerRandomEvent(state); // reserved hook for the event module

                if (checkGameOver(state)) {
                    state.gameOver = true;
                    break;
                }

                if (state.exploreCooldown <= 0) {
                    runExplorationDecision(state); // reserved hook for the exploration module
                    waitForContinue();
                } else {
                    cout << "Exploration is unavailable today. Cooldown: "
                         << state.exploreCooldown << " day(s).\n";
                }

                if (state.exploreCooldown > 0) {
                    state.exploreCooldown--;
                }

                state.gameOver = checkGameOver(state); // check if the game should end after the day's events
            }

            printFinalSummary(state);
            cout << "\nReturning to main menu...\n";

            // Clean up dynamic memory to avoid leaks
            cleanupGame(state);
        }
        else if (choice == 2) {
            // Quit the game
            running = false;
        }
        else {
            cout << "Invalid choice. Please enter 1 or 2.\n";
        }
    }
    // Exit message
    cout << "Thanks for playing!\n";
}
