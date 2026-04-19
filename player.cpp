#include "player.h"
#include <iostream>
#include <limits>

using namespace std;

// Fast-paced version fixed values
const int DAILY_HUNGER_INCREASE = 15;
const int DAILY_THIRST_INCREASE = 15;
const int RESOURCE_CONSUMPTION_REDUCTION = 10; // Reduction in hunger/thirst after consuming resources
const int STATUS_DAMAGE_THRESHOLD = 100;       // Threshold for hunger/thirst causing damage
const int STATUS_DAMAGE_AMOUNT = 15;           // Health damage when hunger/thirst exceeds threshold
const int MEDICINE_HEAL_AMOUNT = 25;           // Medicine healing amount
const int MAX_HEALTH = 100;                    // Maximum health value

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
    return calculateAliveCount(state);
}

int getDailyWaterConsumption(const GameState& state) {
    return calculateAliveCount(state);
}


// ========== Core Functions ==========

/*
 * Consumes daily resources (food and water)
 * Each alive character consumes 1 unit of food and 1 unit of water per day
 * This function only modifies inventory, not character status
 * Uses calculateAliveCount to compute the number of alive characters, avoiding duplicate calculations
 */
void consumeDailyResources(GameState& state) {
    int aliveCount = calculateAliveCount(state);
    
    // Consume food
    int foodNeeded = aliveCount;
    if (state.inventory.food >= foodNeeded) {
        state.inventory.food -= foodNeeded;
	}
    }else {
        state.inventory.food = 0; // Food depleted
    }
    
    // Consume water
    int waterNeeded = aliveCount;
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
    int aliveCount = calculateAliveCount(state);
    
    // Check if there was enough food and water for the day (to decide whether to reduce hunger/thirst)
    bool hadEnoughFood = (state.inventory.food + aliveCount >= aliveCount); // Simplified check
    bool hadEnoughWater = (state.inventory.water + aliveCount >= aliveCount);
    
    for (int i = 0; i < state.teamSize; ++i) {
        if (!state.team[i].alive) continue;
        
        // 1. Daily fixed increase in hunger and thirst
        state.team[i].hunger += DAILY_HUNGER_INCREASE;
        state.team[i].thirst += DAILY_THIRST_INCREASE;
        
        // 2. If there was enough food for the day, reduce hunger
        if (hadEnoughFood) {
            reduceStatus(state.team[i].hunger, RESOURCE_CONSUMPTION_REDUCTION);
        }
        
        // 3. If there was enough water for the day, reduce thirst
        if (hadEnoughWater) {
            reduceStatus(state.team[i].thirst, RESOURCE_CONSUMPTION_REDUCTION);
        }
        
        // 4. Starvation: Check if hunger exceeds threshold and causes starvation damage
        if (state.team[i].hunger > STATUS_DAMAGE_THRESHOLD) {
            state.team[i].health -= STATUS_DAMAGE_AMOUNT;
        }
        
        // 5. Dehydration: Check if thirst exceeds threshold and causes dehydration damage
        if (state.team[i].thirst > STATUS_DAMAGE_THRESHOLD) {
            state.team[i].health -= STATUS_DAMAGE_AMOUNT;
        }
        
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
        std::cout << "No medicine available.\n";
        return;
    }

    std::cout << "\nSelect a character to heal:\n";
    for (int i = 0; i < state.teamSize; ++i) {
        std::cout << i + 1 << ". " << state.team[i].name
                  << " (Health: " << state.team[i].health << "/100, "
                  << (state.team[i].alive ? "Alive" : "Dead") << ")\n";
    }
    std::cout << "0. Cancel (return to medicine menu)\n";
    std::cout << "Your choice: ";

    int choice;
    std::cin >> choice;
    
    // Handle invalid input
    if (std::cin.fail()) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Returning to medicine menu.\n";
        return;
    }

    if (choice == 0) {
        std::cout << "Cancelled. Returning to medicine menu.\n";
        return;
    }

    int index = choice - 1;
    if (index < 0 || index >= state.teamSize) {
        std::cout << "Invalid choice. Returning to medicine menu.\n";
        return;
    }

    bool success = useMedicine(state, index);
    if (!success) {
        std::cout << "Failed to use medicine. Returning to medicine menu.\n";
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
        std::cout << "No medicine available in inventory.\n";
        return false;
    }
    
    // 2. Validate character index
    if (characterIndex < 0 || characterIndex >= state.teamSize) {
        std::cout << "Invalid character index.\n";
        return false;
    }
    
    // 3. Check if character is alive
    if (!state.team[characterIndex].alive) {
        std::cout << "Cannot use medicine on a dead character.\n";
        return false;
    }
    
    // 4. Optional: Check if character is already at full health
    if (state.team[characterIndex].health >= MAX_HEALTH) {
        std::cout << state.team[characterIndex].name << " is already at full health.\n";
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
    std::cout << "Used 1 medicine on " << state.team[characterIndex].name 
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

