#include "player.h"
#include <iostream>
#include <limits>

using namespace std;

// Fast-paced version fixed values
const int DAILY_HUNGER_INCREASE = 15;
const int DAILY_THIRST_INCREASE = 15;
const int RESOURCE_CONSUMPTION_REDUCTION = 10; // Reduction in hunger/thirst after consuming resources
const int STATUS_DAMAGE_THRESHOLD = 100;       // Threshold for hunger/thirst causing damage
const int STATUS_DAMAGE_AMOUNT = 15;           // Base health damage when hunger/thirst exceeds threshold
const int STATUS_DAMAGE_STEP = 15;             // Extra damage step for severe starvation/dehydration
const int STATUS_DAMAGE_STEP_AMOUNT = 5;       // Additional damage per step above the threshold
const int MEDICINE_HEAL_AMOUNT = 25;           // Medicine healing amount
const int MAX_HEALTH = 100;                    // Maximum health value

static int getDailyStatusIncrease(const GameState& state) {
    if (state.difficulty == 1) return 14;
    if (state.difficulty == 3) return 18;
    return DAILY_HUNGER_INCREASE;
}

static int getResourceRecoveryAmount(const GameState& state) {
    if (state.difficulty == 1) return 12;
    if (state.difficulty == 3) return 7;
    return RESOURCE_CONSUMPTION_REDUCTION;
}

static int getStatusDamageThreshold(const GameState& state) {
    if (state.difficulty == 1) return 105;
    if (state.difficulty == 3) return 90;
    return STATUS_DAMAGE_THRESHOLD;
}

static int getStatusDamageBase(const GameState& state) {
    if (state.difficulty == 3) return 20;
    return STATUS_DAMAGE_AMOUNT;
}

static int getStatusDamageStepAmount(const GameState& state) {
    if (state.difficulty == 3) return 8;
    return STATUS_DAMAGE_STEP_AMOUNT;
}

static int calculateStatusDamage(const GameState& state, int statusValue) {
    int threshold = getStatusDamageThreshold(state);
    if (statusValue <= threshold) {
        return 0;
    }

    int excess = statusValue - threshold;
    int extraSteps = (excess - 1) / STATUS_DAMAGE_STEP;
    return getStatusDamageBase(state) + extraSteps * getStatusDamageStepAmount(state);
}

// ========== Helper Functions ==========

// Reduces a status value (hunger/thirst) by a specified amount
// Ensures the value doesn't go below zero
void reduceStatus(int& value, int amount) {
    if (value > amount) {
        value -= amount;
    } else {
        value = 0;
    }
}

// Calculates the number of alive characters (new helper function for other functions to call, avoids duplicate calculations)
int calculateAliveCount(const GameState& state) {
    int count = 0;
    for (int i = 0; i < state.teamSize; ++i) {
        if (state.team[i].alive)
	{count++;}
    }
    return count;
}


// Calculates daily food and water consumption based on number of alive characters
// Each alive character consumes 1 unit of food and 1 unit of water per day
/*
 Note: Currently, each character consumes food and water at the same rate, 
 so we directly call calculateAliveCount. If different consumption rates 
 for different characters are needed in the future, this function can be optimized.
*/
int getDailyFoodConsumption(const GameState& state) {
    int aliveCount = calculateAliveCount(state);
    if (state.difficulty == 3) {
        return aliveCount + 1;
    }
    return aliveCount;
}

int getDailyWaterConsumption(const GameState& state) {
    int aliveCount = calculateAliveCount(state);
    if (state.difficulty == 3) {
        return aliveCount + 1;
    }
    return aliveCount;
}


// ========== Core Functions ==========

/*
 * Consumes daily resources (food and water)
 * Each alive character consumes 1 unit of food and 1 unit of water per day
 * This function only modifies inventory, not character status
 * Uses calculateAliveCount to compute the number of alive characters, avoiding duplicate calculations
 */
void consumeDailyResources(GameState& state) {
    int foodNeeded = getDailyFoodConsumption(state);
    int waterNeeded = getDailyWaterConsumption(state);
    // Debug: the recovery flags must use the same thresholds as actual consumption.
    state.hadEnoughFoodToday = (state.inventory.food >= foodNeeded);
    state.hadEnoughWaterToday = (state.inventory.water >= waterNeeded);
    
    // Consume food
    if (state.inventory.food >= foodNeeded) {
        state.inventory.food -= foodNeeded;
	}
    else {
        state.inventory.food = 0; // Food depleted
    }
    
    // Consume water
    if (state.inventory.water >= waterNeeded) {
        state.inventory.water -= waterNeeded;
    }
    else {
        state.inventory.water = 0; // Water depleted
    }
}

/*
 * Updates team status for one day
 * Handles hunger/thirst increase, status improvement from resource consumption, and health changes
 * Implemented according to fast-paced version rules
 */
void updateTeamStatusOneDay(GameState& state) {
    int dailyStatusIncrease = getDailyStatusIncrease(state);
    int resourceRecoveryAmount = getResourceRecoveryAmount(state);

    for (int i = 0; i < state.teamSize; ++i) {
        if (!state.team[i].alive) continue;
        
        // 1. Daily fixed increase in hunger and thirst
        state.team[i].hunger += dailyStatusIncrease;
        state.team[i].thirst += dailyStatusIncrease;
        
        // 2. If there was enough food for the day, reduce hunger
        if (state.hadEnoughFoodToday) {
            reduceStatus(state.team[i].hunger, resourceRecoveryAmount);
        }
        
        // 3. If there was enough water for the day, reduce thirst
        if (state.hadEnoughWaterToday) {
            reduceStatus(state.team[i].thirst, resourceRecoveryAmount);
        }
        
        // 4. Starvation: Check if hunger exceeds threshold and causes starvation damage
        state.team[i].health -= calculateStatusDamage(state, state.team[i].hunger);
        
        // 5. Dehydration: Check if thirst exceeds threshold and causes dehydration damage
        state.team[i].health -= calculateStatusDamage(state, state.team[i].thirst);
        
        // 6. Health check: if health <= 0, character dies
        if (state.team[i].health <= 0) {
            state.team[i].alive = false;
            state.team[i].health = 0;
        }
        
        // 7. Health cap protection
        if (state.team[i].health > MAX_HEALTH) {
            state.team[i].health = MAX_HEALTH;
        }
    }
}

// ========== Medicine System ==========

/*
 * Interactive function for player to choose medicine usage
 * Retained in player.cpp, but actual calls should come from the main game flow
 */
void playerChooseMedicine(GameState& state) {
    if (state.inventory.medicine <= 0) {
        cout << "No medicine available.\n";
        return;
    }

    cout << "\nSelect a character to heal:\n";
    for (int i = 0; i < state.teamSize; ++i) {
        cout << i + 1 << ". " << state.team[i].name
                  << " (Health: " << state.team[i].health << "/100, "
                  << (state.team[i].alive ? "Alive" : "Dead") << ")\n";
    }
    cout << "0. Cancel (return to medicine menu)\n";
    cout << "Your choice: ";

    int choice;
    cin >> choice;
    
    // Handle invalid input
    if (cin.fail()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Returning to medicine menu.\n";
        return;
    }

    if (choice == 0) {
        cout << "Cancelled. Returning to medicine menu.\n";
        return;
    }

    int index = choice - 1;
    if (index < 0 || index >= state.teamSize) {
        cout << "Invalid choice. Returning to medicine menu.\n";
        return;
    }

    bool success = useMedicine(state, index);
    if (!success) {
        cout << "Failed to use medicine. Returning to medicine menu.\n";
    }
}

/*
 * Uses medicine to heal a specified character
 * Consumes 1 medicine, restores 25 health points, with cap protection
 * Returns true if successful, false if failed
 */
bool useMedicine(GameState& state, int characterIndex) {
    // 1. Check if medicine is available
    if (state.inventory.medicine <= 0) {
        cout << "No medicine available in inventory.\n";
        return false;
    }
    
    // 2. Validate character index
    if (characterIndex < 0 || characterIndex >= state.teamSize) {
        cout << "Invalid character index.\n";
        return false;
    }
    
    // 3. Check if character is alive
    if (!state.team[characterIndex].alive) {
        cout << "Cannot use medicine on a dead character.\n";
        return false;
    }
    
    // 4. Optional: Check if character is already at full health
    if (state.team[characterIndex].health >= MAX_HEALTH) {
        cout << state.team[characterIndex].name << " is already at full health.\n";
        return false;
    }
    
    // 5. Consume 1 medicine
    state.inventory.medicine--;
    
    // 6. Restore health with cap protection
    int newHealth = state.team[characterIndex].health + MEDICINE_HEAL_AMOUNT;
    if (newHealth > MAX_HEALTH) {
        newHealth = MAX_HEALTH;
    }
    
    int healthRestored = newHealth - state.team[characterIndex].health;
    state.team[characterIndex].health = newHealth;
    
    // 7. Output the result
    cout << "Used 1 medicine on " << state.team[characterIndex].name 
              << ". Health restored by " << healthRestored 
              << " points. Current health: " << state.team[characterIndex].health 
              << "/100.\n";
    
    return true;
}

// ========== Other Functions ==========

// Checks if there's at least one alive character in the team
bool isAnyoneAlive(const GameState& state) {
    for (int i = 0; i < state.teamSize; ++i) {
        if (state.team[i].alive) {
            return true;
        }
    }
    return false;
}

