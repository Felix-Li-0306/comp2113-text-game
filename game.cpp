#include "game.h"

#include <iostream>
#include <string>

using namespace std;

void initNewGame(GameState& state) {
    state.day = 1;
    state.gameOver = false;

    state.inventory.food = 10;
    state.inventory.water = 10;
    state.inventory.medicine = 3;
    state.inventory.tools = 2;

    state.teamSize = 3;
    state.team = new Character[state.teamSize];

    state.team[0] = {"Alice", true, 0, 0, 100};
    state.team[1] = {"Bob",   true, 0, 0, 100};
    state.team[2] = {"Carol", true, 0, 0, 100};
}

void printDailyStatus(const GameState& state) {
    cout << "========================================\n";
    cout << "  Day " << state.day << "\n";
    cout << "----------------------------------------\n";
    cout << "  Inventory:\n";
    cout << "    Food:     " << state.inventory.food     << "\n";
    cout << "    Water:    " << state.inventory.water    << "\n";
    cout << "    Medicine: " << state.inventory.medicine << "\n";
    cout << "    Tools:    " << state.inventory.tools    << "\n";
    cout << "----------------------------------------\n";
    cout << "  Characters:\n";
    for (int i = 0; i < state.teamSize; ++i) {
        const Character& c = state.team[i];
        cout << "    " << c.name
             << " [" << (c.alive ? "Alive" : "Dead") << "]"
             << "  HP:" << c.health
             << "  Hunger:" << c.hunger
             << "  Thirst:" << c.thirst
             << "\n";
    }
    cout << "========================================\n";
}

void runOneDay(GameState& state) {
    printDailyStatus(state);

    // consume resources
    state.inventory.food  -= state.teamSize;
    state.inventory.water -= state.teamSize;

    // update character conditions
    for (int i = 0; i < state.teamSize; ++i) {
        Character& c = state.team[i];
        if (!c.alive) continue;

        if (state.inventory.food < 0) {
            c.hunger += 2;
        }
        if (state.inventory.water < 0) {
            c.thirst += 2;
        }

        // high hunger/thirst causes health loss
        if (c.hunger >= 4 || c.thirst >= 4) {
            c.health -= 10;
        }

        if (c.health <= 0) {
            c.alive = false;
            cout << "  " << c.name << " has died.\n";
        }
    }

    state.day += 1;
}

bool checkGameOver(const GameState& state) {
    if (state.inventory.food < 0 && state.inventory.water < 0) {
        cout << "You have run out of both food and water. Game over.\n";
        return true;
    }
    if (state.inventory.food < 0) {
        cout << "You have run out of food. Game over.\n";
        return true;
    }
    if (state.inventory.water < 0) {
        cout << "You have run out of water. Game over.\n";
        return true;
    }

    bool anyAlive = false;
    for (int i = 0; i < state.teamSize; ++i) {
        if (state.team[i].alive) {
            anyAlive = true;
            break;
        }
    }
    if (!anyAlive) {
        cout << "All characters have died. Game over.\n";
        return true;
    }

    return false;
}

void cleanupGame(GameState& state) {
    delete[] state.team;
    state.team = nullptr;
    state.teamSize = 0;
}

void runGame() {
    cout << "========================================\n";
    cout << "        Welcome to Shelter Seconds      \n";
    cout << "========================================\n";

    int choice = 0;
    while (true) {
        cout << "\nMain Menu:\n";
        cout << "  1. New Game\n";
        cout << "  2. Quit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter 1 or 2.\n";
            continue;
        }

        if (choice == 2) {
            cout << "Goodbye!\n";
            break;
        }

        if (choice != 1) {
            cout << "Invalid choice. Please enter 1 or 2.\n";
            continue;
        }

        // New Game
        GameState state;
        initNewGame(state);
        cout << "\nStarting new game...\n";

        while (!state.gameOver) {
            runOneDay(state);
            if (checkGameOver(state)) {
                state.gameOver = true;
            }
        }

        cleanupGame(state);
        cout << "\nGame session ended. Returning to main menu.\n";
    }
}
