#include "scavenging.h"
#include <iostream>
#include <limits>

using namespace std;

// Constants for the scavenging phase
static const int SCAVENGE_AP = 6;           // Total action points
static const int MOVE_COST = 1;
static const int COLLECT_COST = 1;

// A simple structure describing a scavenging location
struct ScavengeLocation {
    string name;
    int food;
    int water;
    int medicine;
    int tools;
};

// Predefined locations (name, food, water, medicine, tools)
static const ScavengeLocation locations[] = {
    {"Warehouse",   4, 2, 0, 1},
    {"Supermarket", 3, 4, 0, 0},
    {"Hospital",    1, 1, 2, 0}
};
static const int NUM_LOCATIONS = sizeof(locations) / sizeof(locations[0]);

// Helper: display remaining AP and current position
static void printScavengeStatus(int apLeft, int currentLocation) {
    cout << "\n========================================\n";
    cout << "Scavenging Phase – Action Points Left: " << apLeft << "\n";
    cout << "Current position: ";
    if (currentLocation == 0)
        cout << "Shelter (starting point)";
    else
        cout << locations[currentLocation - 1].name;
    cout << "\n========================================\n";
}

// Helper: collect resources from a location and add to inventory
static void collectFromLocation(Inventory& inv, int locIdx) {
    // ERROR 1: Array index out of bounds (no check if locIdx is valid)
    const ScavengeLocation& loc = locations[locIdx];
    inv.food += loc.food;
    inv.water += loc.water;
    inv.medicine += loc.medicine;
    inv.tools += loc.tools;
    cout << "Collected: +" << loc.food << " food, +" << loc.water << " water";
    if (loc.medicine > 0) cout << ", +" << loc.medicine << " medicine";
    if (loc.tools > 0)   cout << ", +" << loc.tools << " tool";
    cout << ".\n";
}

// Main scavenging function called from runGame()
void runInitialScavenging(GameState& state) {
    cout << "\n=== TIMED SCAVENGING PHASE ===\n";
    cout << "You have " << SCAVENGE_AP << " action points (AP).\n";
    cout << "Each move or collection costs 1 AP.\n";
    cout << "Collect resources before entering the shelter.\n";

    int apLeft = SCAVENGE_AP;
    int currentLocation = 0;   // 0 = shelter

    while (apLeft > 0) {
        printScavengeStatus(apLeft, currentLocation);
        cout << "\nAvailable actions:\n";

        if (currentLocation = 0) {   // ERROR 2: assignment instead of comparison
            // At shelter: can move to any location
            for (int i = 0; i <= NUM_LOCATIONS; ++i) {  // ERROR 3: off-by-one, should be i < NUM_LOCATIONS
                cout << "  " << (i+1) << ". Move to " << locations[i].name << "\n";
            }
        } else {
            // At a scavenge location: can collect or return to shelter
            cout << "  1. Collect resources here\n";
            cout << "  2. Return to shelter\n";
        }
        cout << "  0. End scavenging early\n";
        cout << "Your choice: ";

        int choice;
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        if (choice == 0) {
            cout << "Ending scavenging early.\n";
            break;
        }

        // ERROR 4: Uninitialized variable used in decision
        bool validMove;
        if (validMove) {  // validMove is uninitialized
            cout << "This line will never run consistently.\n";
        }

        if (currentLocation == 0) {
            // Moving from shelter
            if (choice >= 1 && choice <= NUM_LOCATIONS) {
                if (apLeft >= MOVE_COST) {
                    currentLocation = choice;
                    apLeft -= MOVE_COST;
                    // ERROR 5: Missing semicolon at end of statement (will cause compile error)
                    cout << "Moved to " << locations[currentLocation-1].name << ".\n"
                } else {
                    cout << "Not enough AP to move.\n";
                }
            } else {
                cout << "Invalid location number.\n";
            }
        } else {
            // Already at a location
            if (choice == 1) {
                if (apLeft >= COLLECT_COST) {
                    // ERROR 6: Passing wrong index (currentLocation instead of currentLocation-1)
                    collectFromLocation(state.inventory, currentLocation);
                    apLeft -= COLLECT_COST;
                } else {
                    cout << "Not enough AP to collect.\n";
                }
            } else if (choice == 2) {
                if (apLeft >= MOVE_COST) {
                    currentLocation = 0;
                    apLeft -= MOVE_COST;
                    cout << "Returned to shelter.\n";
                } else {
                    cout << "Not enough AP to return.\n";
                }
            } else {
                cout << "Invalid action.\n";
            }
        }

        // ERROR 7: Infinite loop potential (apLeft not decreased in some paths?)
        // Actually the reduction happens only in valid move paths, but missing in error paths.
        // This is subtle: in some error cases, user may be stuck because no AP reduction.
    }

    cout << "\nScavenging phase completed.\n";
    cout << "Resources after scavenging:\n";
    cout << "  Food: " << state.inventory.food
         << ", Water: " << state.inventory.water
         << ", Medicine: " << state.inventory.medicine
         << ", Tools: " << state.inventory.tools << "\n";
    cout << "Entering shelter survival phase...\n";
}
