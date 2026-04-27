#include "scavenging.h"
#include "config.h"
#include <iostream>
#include <cstdlib>
#include <limits>
#include <string>
#include <algorithm>

using namespace std;

// ----- Helper: clear input after invalid entry -----
static void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// ----- Location data -----
struct Location {
    string name;
    string description;
};

// Five scavenging locations
static const Location locations[] = {
    {"Your House",      "A partially collapsed house. Some supplies might remain."},
    {"Supermarket",     "Looted but you might find canned food and water."},
    {"Pharmacy",        "Medicines are valuable. Be careful of debris."},
    {"Hardware Store",  "Tools could help in the shelter."},
    {"Fire Station",    "Possible water reserves and tools."}
};
static const int LOCATION_COUNT = sizeof(locations) / sizeof(locations[0]);

// ----- Result of scavenging at a location -----
struct ScavengeResult {
    int food;
    int water;
    int medicine;
    int tools;
    string message;
};

// Generate a random result based on location index (balanced by difficulty)
static ScavengeResult scavengeAtLocation(int locIdx, int difficulty) {
    ScavengeResult res = {0, 0, 0, 0, ""};
    int r = rand() % 100;

    switch (locIdx) {
        case 0: // Your House
            if (r < 40) {
                res.food = rand() % 3 + 1;
                res.water = rand() % 2;
                res.message = "Found some canned food.";
            } else if (r < 70) {
                res.food = rand() % 2;
                res.water = rand() % 3 + 1;
                res.message = "Found bottled water.";
            } else {
                res.medicine = rand() % 2;
                res.message = "Found a first-aid kit.";
            }
            break;
        case 1: // Supermarket
            res.food = rand() % 5 + 2;   // 2-6
            res.water = rand() % 5 + 2;  // 2-6
            res.message = "You grabbed food and water from the shelves.";
            break;
        case 2: // Pharmacy
            res.medicine = rand() % 3 + 1;
            res.message = "You secured some medicine.";
            break;
        case 3: // Hardware Store
            res.tools = rand() % 2 + 1;
            res.message = "You found useful tools.";
            break;
        case 4: // Fire Station
            res.water = rand() % 4 + 3;   // 3-6
            if (rand() % 100 < 30) res.tools = 1;
            res.message = "You tapped into the water supply and maybe a tool.";
            break;
        default:
            res.message = "Nothing useful found.";
            break;
    }

    // Difficulty adjustments: Hard gets slightly less, Easy slightly more (optional)
    if (difficulty == 3) { // Hard
        res.food = max(0, res.food - 1);
        res.water = max(0, res.water - 1);
    } else if (difficulty == 1) { // Easy
        res.food += (rand() % 2);
        res.water += (rand() % 2);
    }
    return res;
}

// ----- Main scavenging phase -----
void runInitialScavenging(GameState& state) {
    cout << "\n========== TIMED SCAVENGING PHASE ==========\n";
    cout << "Before entering the shelter, you have limited time to gather resources.\n";
    cout << "Each action (move or scavenge) costs 1 time unit.\n";

    // Time budget based on difficulty (1=Easy,2=Normal,3=Hard)
    int timeBudget;
    switch (state.difficulty) {
        case 1: timeBudget = 8; break;   // Easy: more time
        case 2: timeBudget = 6; break;   // Normal
        case 3: timeBudget = 5; break;   // Hard: strict limit
        default: timeBudget = 6; break;
    }

    int currentLocation = 0; // Start at house (index 0)
    bool scavenging = true;

    while (scavenging && timeBudget > 0) {
        cout << "\n--- Time left: " << timeBudget << " actions ---\n";
        cout << "Current location: " << locations[currentLocation].name << "\n";
        cout << locations[currentLocation].description << "\n\n";
        cout << "What do you want to do?\n";
        cout << "1. Scavenge here (cost 1 time)\n";
        cout << "2. Move to another location (cost 1 time)\n";
        cout << "3. End scavenging and enter shelter\n";
        cout << "Choice: ";

        int choice;
        if (!(cin >> choice)) {
            clearInput();
            cout << "Invalid input. Please enter 1, 2 or 3.\n";
            continue;
        }

        if (choice == 1) {
            // Scavenge current location
            if (timeBudget < 1) {
                cout << "Not enough time!\n";
                continue;
            }
            timeBudget--;

            ScavengeResult result = scavengeAtLocation(currentLocation, state.difficulty);
            state.inventory.food += result.food;
            state.inventory.water += result.water;
            state.inventory.medicine += result.medicine;
            state.inventory.tools += result.tools;

            cout << result.message << "\n";
            if (result.food > 0)     cout << "  +" << result.food << " food\n";
            if (result.water > 0)    cout << "  +" << result.water << " water\n";
            if (result.medicine > 0) cout << "  +" << result.medicine << " medicine\n";
            if (result.tools > 0)    cout << "  +" << result.tools << " tool\n";
        }
        else if (choice == 2) {
            // Move to another location
            if (timeBudget < 1) {
                cout << "Not enough time to move!\n";
                continue;
            }
            cout << "\nAvailable locations:\n";
            for (int i = 0; i < LOCATION_COUNT; ++i) {
                cout << "  " << (i+1) << ". " << locations[i].name << "\n";
            }
            cout << "Select destination (1-" << LOCATION_COUNT << "): ";
            int dest;
            if (!(cin >> dest)) {
                clearInput();
                cout << "Invalid input. Movement cancelled.\n";
                continue;
            }
            if (dest < 1 || dest > LOCATION_COUNT) {
                cout << "Invalid location number.\n";
                continue;
            }
            currentLocation = dest - 1;
            timeBudget--;
            cout << "You moved to " << locations[currentLocation].name << ".\n";
        }
        else if (choice == 3) {
            scavenging = false;
            cout << "You decide to head back to the shelter.\n";
        }
        else {
            cout << "Invalid choice. Please enter 1, 2 or 3.\n";
        }
    }

    if (timeBudget <= 0 && scavenging) {
        cout << "\nYour scavenging time ran out! You must return to the shelter.\n";
    }

    const DifficultyConfig baseSupplies = getDifficultyConfig(state.difficulty);

    cout << "\nScavenging phase ended.\n";
    cout << "As you open the shelter, you discover its emergency stock for this difficulty:\n";
    cout << "  Base food: " << baseSupplies.startFood
         << ", Base water: " << baseSupplies.startWater
         << ", Base medicine: " << baseSupplies.startMedicine
         << ", Base tools: " << baseSupplies.startTools << "\n";
    cout << "Resources carried to shelter:\n";
    cout << "  Food: " << state.inventory.food
         << ", Water: " << state.inventory.water
         << ", Medicine: " << state.inventory.medicine
         << ", Tools: " << state.inventory.tools << "\n";
    cout << "========================================\n";

    // Pause before continuing to survival phase
    cout << "Press Enter to enter the shelter...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}
