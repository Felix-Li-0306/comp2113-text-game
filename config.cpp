#include "config.h"
#include <iostream>
#include <limits>
using namespace std;

DifficultyConfig getDifficultyConfig(int difficultyChoice) {
    DifficultyConfig cfg;
    if (difficultyChoice == 1) {       // Easy
        cfg.startFood     = 60;
        cfg.startWater    = 60;
        cfg.startMedicine = 4;
        cfg.startTools    = 2;
        cfg.dayTarget     = 15;
        cfg.eventPressure = 0.7f;
    } else if (difficultyChoice == 3) { // Hard
        cfg.startFood     = 48;
        cfg.startWater    = 48;
        cfg.startMedicine = 2;
        cfg.startTools    = 0;
        cfg.dayTarget     = 15;
        cfg.eventPressure = 1.3f;
    } else {                            // Normal (default)
        cfg.startFood     = 54;
        cfg.startWater    = 54;
        cfg.startMedicine = 3;
        cfg.startTools    = 1;
        cfg.dayTarget     = 15;
        cfg.eventPressure = 1.0f;
    }
    return cfg;
}

void chooseDifficulty(GameState& state) {
    cout << "\n========================================\n";
    cout << "\nSelect difficulty:\n";
    cout << "1. Easy\n";
    cout << "2. Normal\n";
    cout << "3. Hard\n";
    cout << "Your choice: ";

    int choice;
    while (!(cin >> choice) || choice < 1 || choice > 3) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Enter 1, 2 or 3: ";
    }
    state.difficulty = choice;
}