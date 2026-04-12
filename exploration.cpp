#include "exploration.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <vector>

using namespace std;

// Helper: Count alive characters and collect their indices
static int countAlive(const GameState& state) {
    int cnt = 0;
    for (int i = 0; i < state.teamSize; ++i) {
        if (state.team[i].alive) ++cnt;
    }
    return cnt;
}

// Helper: Display alive characters and let player choose one
// Returns the index of chosen character, or -1 if none available / input invalid
static int chooseExplorer(const GameState& state) {
    vector<int> aliveIndices;
    for (int i = 0; i < state.teamSize; ++i) {
        if (state.team[i].alive) {
            aliveIndices.push_back(i);
        }
    }

    if (aliveIndices.empty()) {
        cout << "No one is alive to explore.\n";
        return -1;
    }

    cout << "\n--- Exploration ---\n";
    cout << "Choose a character to send out:\n";
    for (size_t j = 0; j < aliveIndices.size(); ++j) {
        int idx = aliveIndices[j];
        cout << "  " << (j + 1) << ". " << state.team[idx].name
             << " (Health: " << state.team[idx].health
             << ", Hunger: " << state.team[idx].hunger
             << ", Thirst: " << state.team[idx].thirst << ")\n";
    }
    cout << "Enter number (1-" << aliveIndices.size() << ") or 0 to cancel: ";

    int choice;
    cin >> choice;
    if (choice == 0) return -1;
    if (choice >= 1 && choice <= (int)aliveIndices.size()) {
        return aliveIndices[choice - 1];
    }
    cout << "Invalid choice. Exploration cancelled.\n";
    return -1;
}

// Generate a random exploration outcome and apply changes.
// Outcome types: positive (gain resources), neutral (nothing), negative (injury/loss).
static void applyExplorationResult(GameState& state, int explorerIdx) {
    // Simple random outcome: 40% positive, 30% neutral, 30% negative
    int r = rand() % 100;
    string explorerName = state.team[explorerIdx].name;

    if (r < 40) { // Positive outcome
        int gainFood = rand() % 5 + 1;   // 1 to 5 food
        int gainWater = rand() % 5 + 1;  // 1 to 5 water
        int gainMedicine = rand() % 2;   // 0 or 1 medicine
        int gainTools = rand() % 2;      // 0 or 1 tool

        state.inventory.food += gainFood;
        state.inventory.water += gainWater;
        state.inventory.medicine += gainMedicine;
        state.inventory.tools += gainTools;

        cout << explorerName << " found useful supplies!\n";
        cout << "  +" << gainFood << " food, +" << gainWater << " water";
        if (gainMedicine > 0) cout << ", +" << gainMedicine << " medicine";
        if (gainTools > 0) cout << ", +" << gainTools << " tool";
        cout << ".\n";
    }
    else if (r < 70) { // Neutral outcome
        cout << explorerName << " searched but found nothing valuable.\n";
    }
    else { // Negative outcome
        int damage = rand() % 30 + 10;  // 10 to 39 damage
        state.team[explorerIdx].health -= damage;
        cout << explorerName << " was injured during exploration!\n";
        cout << "  -" << damage << " health (now " << state.team[explorerIdx].health << ").\n";

        if (state.team[explorerIdx].health <= 0) {
            state.team[explorerIdx].alive = false;
            state.team[explorerIdx].health = 0;
            cout << explorerName << " did not survive the injury...\n";
        }
    }
}

// Main exploration decision function called from game.cpp
void runExplorationDecision(GameState& state) {
    // Only allow exploration if at least one character is alive
    if (countAlive(state) == 0) {
        return;
    }

    // Ask player if they want to explore today
    cout << "\nDo you want to send someone to explore outside? (1 = Yes, 0 = No): ";
    int want;
    cin >> want;
    if (want != 1) {
        cout << "No exploration today.\n";
        return;
    }

    // Choose an explorer
    int explorerIdx = chooseExplorer(state);
    if (explorerIdx == -1) {
        cout << "Exploration cancelled.\n";
        return;
    }

    // Apply a random outcome
    applyExplorationResult(state, explorerIdx);
}
