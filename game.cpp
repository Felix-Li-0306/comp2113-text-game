#include "game.h"

#include <iostream>
#include <limits>

using namespace std;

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
    (void)state;
}

void printDailyStatus(const GameState& state) {
    // Wang Yujin:
    // print day, inventory, and character status clearly
    (void)state;
}

void runOneDay(GameState& state) {
    // Chen Yilin:
    // implement one-day progression with minimal stage-1 logic
    (void)state;
}

bool checkGameOver(const GameState& state) {
    // Zhao Yiwei:
    // return whether the game should stop
    (void)state;
    return false;
}

void cleanupGame(GameState& state) {
    // shared cleanup:
    // release dynamic memory before leaving a game session
    (void)state;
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

            // Initialize a new game
            initNewGame(state);
            cout << "\nA new game has started.\n";

            // Main game loop
            // Each iteration represents one day in the game
            while (!state.gameOver) {
                printDailyStatus(state); // show the current day, inventory, and character status
                runOneDay(state); // progress the game by one day
                state.gameOver = checkGameOver(state); // check if the game should end after the day's events
            }

            cout << "\nGame Over. Returning to main menu...\n";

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
