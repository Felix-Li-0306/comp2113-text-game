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
        cfg.startTools    = 2; // [CHANGED] 1 -> 2: give player a taste of tools mechanic
        cfg.dayTarget     = 10;
        cfg.eventPressure = 0.45f; // [CHANGED] 0.55 -> 0.45: Easy should feel relaxed
    } else if (difficultyChoice == 3) { // Hard
        cfg.startFood     = 6; // [CHANGED] 8 -> 6: immediate resource pressure from day 1
        cfg.startWater    = 6; // [CHANGED] 8 -> 6: water crisis arrives faster
        cfg.startMedicine = 0;
        cfg.startTools    = 2; // [CHANGED] 0 -> 2: player needs tools for high-risk-high-reward gameplay
        cfg.dayTarget     = 20; // [CHANGED] 10 -> 20: Hard must feel like a long haul
        cfg.eventPressure = 0.85f; // [CHANGED] 0.90 -> 0.85: events are still frequent but not overwhelming
    } else {                            // Normal (default)
        cfg.startFood     = 12; // [CHANGED] 14 -> 12: reduce early-game buffer
        cfg.startWater    = 12; // [CHANGED] 14 -> 12
        cfg.startMedicine = 1;
        cfg.startTools    = 2; // [CHANGED] 1 -> 2: more opportunities to experience tools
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
