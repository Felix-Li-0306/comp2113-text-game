#include "config.h"
#include <iostream>
#include <limits>
using namespace std;

DifficultyConfig getDifficultyConfig(int difficultyChoice) {
    DifficultyConfig cfg;
    if (difficultyChoice == 1) {       // Easy
        cfg.startFood     = 15;
        cfg.startWater    = 15;
        cfg.startMedicine = 0;
        cfg.startTools    = 1; 
        cfg.dayTarget     = 10;
        cfg.eventPressure = 0.40f;
    } else if (difficultyChoice == 3) { // Hard
        cfg.startFood     = 4; // [CHANGED] 8 -> 4: immediate resource pressure from day 1
        cfg.startWater    = 4; // [CHANGED] 8 -> 4: water crisis arrives faster
        cfg.startMedicine = 0;
        cfg.startTools    = 1;
        cfg.dayTarget     = 20;
        cfg.eventPressure = 0.90f;
    } else {                            // Normal (default)
        cfg.startFood     = 10; // [CHANGED] 14 -> 10: reduce early-game buffer
        cfg.startWater    = 10; // [CHANGED] 14 -> 10
        cfg.startMedicine = 0;
        cfg.startTools    = 1; 
        cfg.dayTarget     = 14; // [CHANGED] 8 -> 14: Normal needs meaningful mid-game pressure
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
