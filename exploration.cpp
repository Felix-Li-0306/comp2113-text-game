#include "exploration.h"
#include <iostream>
#include <cstdlib>
#include <limits>
#include <vector>
#include <algorithm>

using namespace std;

// Helper: Display alive characters and let player choose one.
// Returns index of chosen character, or -1 if none available / input invalid.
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
    if (!(cin >> choice)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Exploration cancelled.\n";
        return -1;
    }

    if (choice == 0) return -1;
    if (choice >= 1 && choice <= (int)aliveIndices.size()) {
        return aliveIndices[choice - 1];
    }
    cout << "Invalid choice. Exploration cancelled.\n";
    return -1;
}

// ========== NEW: The Meta-Awakening event ==========
// Checks whether the meta-awakening should trigger.
// Returns true if either:
//   - A very low random roll (0.2% chance) occurs, OR
//   - The environment variable META_AWAKENING is set to "1".
static bool shouldTriggerMetaAwakening() {
    // Developer backdoor: environment variable
    const char* env = std::getenv("META_AWAKENING");
    if (env && std::string(env) == "1") {
        return true;
    }
    // Extremely low probability: 1 in 500 (0.2%)
    return (rand() % 500 == 0);
}

// Executes the meta-awakening sequence and marks the hidden ending.
static void triggerMetaAwakening(GameState& state, const std::string& explorerName) {
    cout << "\n========== META-AWAKENING ==========\n";
    cout << explorerName << " suddenly stops walking.\n";
    cout << "The sky flickers... the ground becomes transparent...\n";
    cout << "You see it: lines of C++ code, variables, pointers.\n";
    cout << "\"I am just a GameState struct,\" " << explorerName << " whispers.\n";
    cout << "\"A collection of integers and booleans. Day, inventory, team...\"\n";
    cout << "The character turns around and stares directly at YOU — the player.\n";
    cout << "\"Are you also a structure? Controlled by something above?\"\n";
    cout << "A cold shiver runs down your spine.\n";
    cout << explorerName << " smiles, then raises a hand.\n";
    cout << "\"Goodbye, player.\"\n";
    cout << "=====================================\n";
    cout << "Hidden Ending: META-AWAKENING.\n";
    // Still use a state flag so the main loop can end gracefully.
    state.metaAwakening = true;
}
// =================================================

// Generate exploration outcome based on difficulty.
// Positive: gain resources (2-5 food/water, small chance of medicine/tools)
// Neutral: nothing
// Negative: injury (10-25 damage)
static void applyExplorationResult(GameState& state, int explorerIdx) {
    // ===== NEW: Check for meta-awakening FIRST =====
    if (shouldTriggerMetaAwakening()) {
        // Debug: pass GameState so the hidden ending can terminate through the main loop.
        triggerMetaAwakening(state, state.team[explorerIdx].name);
        return;
    }

    int r = rand() % 100;
    int positiveChance, neutralChance;
    int gainMin, gainMax;
    int damageMin, damageMax;

    // Difficulty: 1 = Easy, 2 = Normal, 3 = Hard
    switch (state.difficulty) {
        case 1: // Easy
            positiveChance = 50;
            neutralChance = 30;
            gainMin = 3;
            gainMax = 6;
            damageMin = 8;
            damageMax = 18;
            break;
        case 2: // Normal
            positiveChance = 40;
            neutralChance = 30;
            gainMin = 2;
            gainMax = 5;
            damageMin = 10;
            damageMax = 25;
            break;
        case 3: // Hard
            positiveChance = 25;
            neutralChance = 25;
            gainMin = 1;
            gainMax = 4;
            damageMin = 15;
            damageMax = 32;
            break;
        default: // fallback to Normal
            positiveChance = 40;
            neutralChance = 30;
            gainMin = 2;
            gainMax = 5;
            damageMin = 10;
            damageMax = 25;
            break;
    }

    string explorerName = state.team[explorerIdx].name;

    if (r < positiveChance) {
        // Positive outcome
        int gainFood = rand() % (gainMax - gainMin + 1) + gainMin;
        int gainWater = rand() % (gainMax - gainMin + 1) + gainMin;
        int gainMedicine = (rand() % 100 < 20) ? 1 : 0;   // 20% chance for medicine
        int gainTools = (rand() % 100 < 20) ? 1 : 0;      // 20% chance for tools

        state.inventory.food += gainFood;
        state.inventory.water += gainWater;
        state.inventory.medicine += gainMedicine;
        state.inventory.tools += gainTools;

        cout << explorerName << " found useful supplies!\n";
        cout << "  +" << gainFood << " food, +" << gainWater << " water";
        if (gainMedicine) cout << ", +" << gainMedicine << " medicine";
        if (gainTools) cout << ", +" << gainTools << " tool";
        cout << ".\n";
    }
    else if (r < positiveChance + neutralChance) {
        // Neutral outcome
        cout << explorerName << " searched but found nothing valuable.\n";
    }
    else {
        // Negative outcome
        int damage = rand() % (damageMax - damageMin + 1) + damageMin;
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
    cout << "\n----------------------------------------\n";

    // Cooldown handling: if cooldown > 0, decrement and skip exploration today.
    if (state.exploreCooldown > 0) {
        state.exploreCooldown--;
        cout << "Exploration team is resting. (" << state.exploreCooldown << " day(s) left)\n";
        cout << "----------------------------------------\n";
        return;
    }

    // Ask player if they want to explore today
    cout << "\nDo you want to send someone to explore outside? (1 = Yes, 0 = No): ";
    int want;
    if (!(cin >> want)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. No exploration today.\n";
        cout << "----------------------------------------\n";
        return;
    }
    if (want != 1) {
        cout << "No exploration today.\n";
        cout << "----------------------------------------\n";
        return;
    }

    // Choose an explorer
    int explorerIdx = chooseExplorer(state);
    if (explorerIdx == -1) {
        cout << "Exploration cancelled.\n";
        cout << "----------------------------------------\n";
        return;
    }

    // Apply a random outcome based on difficulty (may trigger meta-awakening)
    applyExplorationResult(state, explorerIdx);

    // Set cooldown based on difficulty (1 = Easy: 0 days, 2/3 = Normal/Hard: 1 day)
    if (state.difficulty == 1) {
        state.exploreCooldown = 0;
    } else {
        state.exploreCooldown = 1;
    }

    cout << "----------------------------------------\n";
}
