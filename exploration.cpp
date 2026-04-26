#include "exploration.h"
#include <iostream>
#include <cstdlib>
#include <limits>
#include <vector>
#include <algorithm>

using namespace std;

// Helper: Count alive characters
static int countAlive(const GameState& state) {
    int cnt = 0;
    for (int i = 0; i < state.teamSize; ++i) {
        if (state.team[i].alive) ++cnt;
    }
    return cnt;
}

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
//   - A very low random roll (0.1% chance) occurs, OR
//   - The environment variable META_AWAKENING is set to "1".
static bool shouldTriggerMetaAwakening() {
    // Developer backdoor: environment variable
    const char* env = std::getenv("META_AWAKENING");
    if (env && std::string(env) == "1") {
        return true;
    }
    // Extremely low probability: 1 in 1000 (0.1%)
    return (rand() % 1000 == 0);
}

// Executes the meta-awakening sequence, breaks the fourth wall, then terminates the program.
static void triggerMetaAwakening(GameState& state, const std::string& explorerName) {    //[CHANGED] added GameState& state parameter to fix the compile error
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

/* [CHANGED] applyExplorationResult:
   1. Added bool toolUsed parameter.
   2. Restructured difficulty switch: Normal gets most neutral outcomes (stable feel); Hard gets high-risk-high-reward (few neutral, bigger gains AND bigger damage).
   3. Added tools boost block: increases positiveChance, bonus resources on success, halved damage on failure. Boost values differ by difficulty.
   4. Hard mode: higher rare-item (medicine/tools) drop rates on positive outcome.
   5. Updated triggerMetaAwakening call to pass state parameter (bug fix).
*/
static void applyExplorationResult(GameState& state, int explorerIdx, bool toolUsed) {    //[CHANGED] added bool toolUsed
    // ===== NEW: Check for meta-awakening FIRST =====
    if (shouldTriggerMetaAwakening()) {
        triggerMetaAwakening(state, state.team[explorerIdx].name);    // [CHANGED] pass state to fix the missing-parameter bug
        return; // [CHANGED] return instead of exit(0): let checkGameOver handle the ending
    }

    /* [CHANGED] Difficulty-based probability and range setup.
    Design intent:    
       Easy:   low-risk low-reward, many neutral outcomes    
       Normal: most neutral outcomes — predictable, plannable    
       Hard:   high-risk HIGH-reward, almost no neutral — every run is a gamble
    */
    int r = rand() % 100;
    int positiveChance, neutralChance, negativeChance;
    int gainMin, gainMax;      // resource gain range
    int damageMin, damageMax;  // damage range

    // Difficulty: 1 = Easy, 2 = Normal, 3 = Hard
    switch (state.difficulty) {
        case 1: // Easy
            positiveChance = 50;
            neutralChance = 30;
            negativeChance = 20;
            gainMin = 2; gainMax = 4;        // [CHANGED] gainMax 5->4: Easy gain is modest
            damageMin = 8; damageMax = 18;   // [CHANGED] lower injury for Easy
            break;
        case 2: // Normal
            positiveChance = 35;             // [CHANGED] 40->35
            neutralChance = 40;              // [CHANGED] 30->40: Normal has the most neutral outcomes
            negativeChance = 25;             // [CHANGED] 30->25
            gainMin = 2; gainMax = 5;
            damageMin = 10; damageMax = 22;  // [CHANGED] damageMax 25->22
            break;
        case 3: // Hard
            positiveChance = 40;             // [CHANGED] 30->40: positive rate is HIGHER than Normal
            neutralChance = 10;              // [CHANGED] 25->10: almost no neutral, every run matters
            negativeChance = 50;             // [CHANGED] 45->50: biggest negative chance
            gainMin = 4; gainMax = 8;        // [CHANGED] 2-5 -> 4-8: large haul on success
            damageMin = 20; damageMax = 40;  // [CHANGED] 10-25 -> 20-40: serious injury on failure
            break;
        default: // fallback to Normal
            positiveChance = 35;
            neutralChance = 40;
            negativeChance = 25;
            gainMin = 2; gainMax = 5;
            damageMin = 10; damageMax = 22;
            break;
    }

    // [NEW] Tools boost block: apply bonus when player used a tool.    
    // Hard gets stronger boost to reinforce the high-stakes feel.    
    if (toolUsed) {
        int boostAmount = (state.difficulty == 3) ? 30 : 20; // [NEW] Hard: +30%, others: +20%
        int cap         = (state.difficulty == 3) ? 80 : 75; // [NEW] Hard cap 80%, Normal/Easy cap 75%
        positiveChance  = min(positiveChance + boostAmount, cap);
        cout << ">> The tool gives you an edge. Exploration conditions improved!\n";
    }
    
    string explorerName = state.team[explorerIdx].name;

    if (r < positiveChance) {
        // Positive outcome
        int bonusResources = 0;
        if (toolUsed) {
        // [NEW] Tools bonus resources: Hard gets +2, Normal/Easy get +1
            bonusResources = (state.difficulty == 3) ? 2 : 1;        }
        int gainFood  = rand() % (gainMax - gainMin + 1) + gainMin + bonusResources; // [CHANGED] added bonusResources
        int gainWater = rand() % (gainMax - gainMin + 1) + gainMin + bonusResources; // [CHANGED] added bonusResources
        // [CHANGED] Hard mode: higher drop rates for rare items (medicine and tools)
        int gainMedicine = 0;        
        int gainTools    = 0;        
        if (state.difficulty == 3) {            
            gainMedicine = (rand() % 100 < 40) ? 1 : 0; // [CHANGED] Hard: 20%->40%
            gainTools    = (rand() % 100 < 35) ? 1 : 0; // [CHANGED] Hard: 20%->35%
        } else {
            gainMedicine = (rand() % 100 < 20) ? 1 : 0; // [UNCHANGED] Easy/Normal: 20%
            gainTools    = (rand() % 100 < 20) ? 1 : 0; // [UNCHANGED] Easy/Normal: 20%
        }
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
        // [NEW] Tools damage mitigation: halve the injury when tool was used
        if (toolUsed) {
            damage /= 2;
            cout << explorerName << " ran into danger, but the tool provided protection!\n";
        } else {
            cout << explorerName << " was injured during exploration!\n";
        }
        
        cout << "  -" << damage << " health (now ";
        state.team[explorerIdx].health -= damage;
        cout << state.team[explorerIdx].health << ").\n";

        if (state.team[explorerIdx].health <= 0) {
            state.team[explorerIdx].alive = false;
            state.team[explorerIdx].health = 0;
            cout << explorerName << " did not survive the injury...\n";
        }
    }
}

// Main exploration decision function called from game.cpp
// [CHANGED] runExplorationDecision: added tools usage prompt before exploration.
// (New block is clearly marked.)
void runExplorationDecision(GameState& state) {
    // Cooldown handling: if cooldown > 0, decrement and skip exploration today.
    if (state.exploreCooldown > 0) {
        state.exploreCooldown--;
        cout << "Exploration team is resting. (" << state.exploreCooldown << " day(s) left)\n";
        return;
    }

    // Only allow exploration if at least one character is alive
    if (countAlive(state) == 0) {
        return;
    }

    // Ask player if they want to explore today
    cout << "\nDo you want to send someone to explore outside? (1 = Yes, 0 = No): ";
    int want;
    if (!(cin >> want)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. No exploration today.\n";
        return;
    }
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

    // ================================================================    
    // [NEW] Tools usage prompt — inserted between chooseExplorer() and applyExplorationResult(). Skipped entirely if tools == 0.
    bool toolUsed = false;
    if (state.inventory.tools > 0) {
        if (state.difficulty == 3) {
            // Hard mode: stronger boost, emphasise high-stakes feel
            cout << "\nYou have " << state.inventory.tools << " tool(s).\n";
            cout << "[HARD] Use a tool for this run? "
                << "(+30% success chance, +4 bonus resources, injury halved)\n";
        } else {
            cout << "\nYou have " << state.inventory.tools << " tool(s).\n";
            cout << "Use a tool to boost exploration? "
                << "(+20% success chance, +2 bonus resources, injury halved)\n";
        }
        cout << "(1 = Yes, 0 = No): ";
        int toolChoice;
        if (!(cin >> toolChoice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Proceeding without tool.\n";
        } else if (toolChoice == 1) {
            state.inventory.tools--;
            toolUsed = true;
            cout << ">> You pack the tool carefully. Ready to go.\n";
        }
    }    
    // ================================================================


    
    // Apply a random outcome based on difficulty (may trigger meta-awakening)
     // [CHANGED] Pass toolUsed to applyExplorationResult
    applyExplorationResult(state, explorerIdx, toolUsed);

    // Set cooldown based on difficulty (1 = Easy: 0 days, 2/3 = Normal/Hard: 1 day)
    if (state.difficulty == 1) {
        state.exploreCooldown = 0;
    } else {
        state.exploreCooldown = 1;
    }
}
