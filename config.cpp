#include "config.h"
#include <iostream>
#include <limits>
using namespace std;

DifficultyConfig getDifficultyConfig(int difficultyChoice) {
    DifficultyConfig cfg;
    if (difficultyChoice == 1) {       // Easy
        cfg.startFood     = 18;
        cfg.startWater    = 18;
        cfg.startMedicine = 2;
        cfg.startTools    = 1;
        cfg.dayTarget     = 10;
        cfg.eventPressure = 0.55f;
    } else if (difficultyChoice == 3) { // Hard
        cfg.startFood     = 11;
        cfg.startWater    = 11;
        cfg.startMedicine = 1;
        cfg.startTools    = 0;
        cfg.dayTarget     = 7;
        cfg.eventPressure = 0.80f;
    } else {                            // Normal (default)
        cfg.startFood     = 14;
        cfg.startWater    = 14;
        cfg.startMedicine = 1;
        cfg.startTools    = 1;
        cfg.dayTarget     = 8;
        cfg.eventPressure = 0.70f;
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