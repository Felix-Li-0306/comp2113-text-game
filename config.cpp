#include "config.h"
#include <iostream>
#include <limits>
using namespace std;

DifficultyConfig getDifficultyConfig(int difficultyChoice) {
    DifficultyConfig cfg;
    if (difficultyChoice == 1) {       // Easy
        cfg.startFood     = 20;
        cfg.startWater    = 20;
        cfg.startMedicine = 3;
        cfg.startTools    = 3;
        cfg.dayTarget     = 10;
        cfg.eventPressure = 0.40f;
    } else if (difficultyChoice == 3) { // Hard
        cfg.startFood     = 5;
        cfg.startWater    = 5;
        cfg.startMedicine = 0;
        cfg.startTools    = 1;
        cfg.dayTarget     = 20;
        cfg.eventPressure = 0.90f;
    } else {                            // Normal (default)
        cfg.startFood     = 12;
        cfg.startWater    = 12;
        cfg.startMedicine = 1;
        cfg.startTools    = 2;
        cfg.dayTarget     = 14;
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
