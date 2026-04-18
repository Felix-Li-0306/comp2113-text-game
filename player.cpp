#include "player.h"
#include <iostream>
using namespace std;
// Reduces a status value (hunger/thirst) by a specified amount
// Ensures the value doesn't go below zero
void reduceStatus(int& value, int amount) {
    if (value > amount) {
        value -= amount;
    } else {
        value = 0;
    }
}

// Calculates daily food consumption based on number of alive characters
// Each alive character consumes 1 unit of food per day
int getDailyFoodConsumption(const GameState& state) {
    int aliveCount = 0;
    for (int i = 0; i < state.teamSize; ++i) {
        if (state.team[i].alive) {
            aliveCount++;
        }
    }
    return aliveCount;
}

// Calculates daily water consumption based on number of alive characters
// Each alive character consumes 1 unit of water per day
int getDailyWaterConsumption(const GameState& state) {
    int aliveCount = 0;
    for (int i = 0; i < state.teamSize; ++i) {
        if (state.team[i].alive) {
            aliveCount++;
        }
    }
    return aliveCount;
}

// Applies damage to all alive characters due to food shortage
// Each unit of food shortage causes 5 damage points to each character
void applyStarvationDamage(GameState& state, int foodShortage) {
    for (int i = 0; i < state.teamSize; ++i) {
        if (state.team[i].alive) {
            state.team[i].health -= foodShortage * 5;
            
            // Prevent health from going negative
            if (state.team[i].health <= 0) {
                state.team[i].alive = false;
                state.team[i].health = 0;
            }
        }
    }
}

// Applies damage to all alive characters due to water shortage
// Each unit of water shortage causes 5 damage points to each character
void applyDehydrationDamage(GameState& state, int waterShortage) {
    for (int i = 0; i < state.teamSize; ++i) {
        if (state.team[i].alive) {
            state.team[i].health -= waterShortage * 5;
            
            // Prevent health from going negative
            if (state.team[i].health <= 0) {
                state.team[i].alive = false;
                state.team[i].health = 0;
            }
        }
    }
}


/*
 * Uses medicine to heal a specified character.
 * Consumes 1 medicine to restore 25 health points to the target character.
 * Includes health cap protection (max 100 health).
 * 
 * @param state:The current game state
 * @param characterIndex:The index of the character to heal
 * @return true if medicine was successfully used, false otherwise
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
    cout << "0. Cancel\n";
    cout << "Your choice: ";

    int choice;
    cin >> choice;

    if (choice == 0) {
        cout << "Cancelled.\n";
        return;
    }

    int index = choice - 1;
    if (index < 0 || index >= state.teamSize) {
        cout << "Invalid choice.\n";
        return;
    }

    bool success = useMedicine(state, index);
    if (!success) {
        cout << "Failed to use medicine.\n";
    }
}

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
    if (state.team[characterIndex].health >= 100) {
        std::cout << state.team[characterIndex].name << " is already at full health.\n";
        return false;
    }
    
    // 5. Consume 1 medicine
    state.inventory.medicine--;
    
    // 6. Restore health (25 points) with cap protection
    int newHealth = state.team[characterIndex].health + 25;
    if (newHealth > 100) {
        newHealth = 100;
    }
    
    int healthRestored = newHealth - state.team[characterIndex].health;
    state.team[characterIndex].health = newHealth;
    
    // 7. Output the result
    std::cout << "Used 1 medicine on " << state.team[characterIndex].name 
              << ". Health restored by " << healthRestored 
              << " points. Current health: " << state.team[characterIndex].health 
              << "/100.\n";
    
    // 8. Re-check character vital status (in case rescued from near-death)
    // This is for completeness, though we already checked alive status
    if (state.team[characterIndex].health > 0 && !state.team[characterIndex].alive) {
        state.team[characterIndex].alive = true;
    }
    
    return true;
}


// Updates character vital status (alive/dead) based on health
// Marks characters as dead if their health drops to 0 or below
void refreshCharacterVitalStatus(GameState& state) {
    for (int i = 0; i < state.teamSize; ++i) {
        if (state.team[i].alive && state.team[i].health <= 0) {
            state.team[i].alive = false;
            state.team[i].health = 0;
        }
    }
}

// Checks if there's at least one alive character in the team
bool isAnyoneAlive(const GameState& state) {
    for (int i = 0; i < state.teamSize; ++i) {
        if (state.team[i].alive) {
            return true;
        }
    }
    return false;
}

// Core function: Updates character status for a new day
// Handles resource consumption, status deterioration, and health effects
void updateCharactersDaily(GameState& state) {
    // 1. Calculate number of alive characters
    const int aliveCount = getDailyFoodConsumption(state);
    
    // If no one is alive, skip further processing
    if (aliveCount == 0) {
        return;
    }

    // 2. Process food consumption
    const int foodNeeded = aliveCount;
    if (state.inventory.food >= foodNeeded) {
        // Sufficient food: reduce inventory and improve hunger status
        state.inventory.food -= foodNeeded;
        for (int i = 0; i < state.teamSize; ++i) {
            if (state.team[i].alive) {
                reduceStatus(state.team[i].hunger, 20);
            }
        }
    } else {
        // Food shortage: apply damage to all characters
        const int shortage = foodNeeded - state.inventory.food;
        state.inventory.food = 0;
        applyStarvationDamage(state, shortage);
        std::cout << "Food shortage! Everyone suffers from starvation damage.\n";
    }

    // 3. Process water consumption
    const int waterNeeded = aliveCount;
    if (state.inventory.water >= waterNeeded) {
        // Sufficient water: reduce inventory and improve thirst status
        state.inventory.water -= waterNeeded;
        for (int i = 0; i < state.teamSize; ++i) {
            if (state.team[i].alive) {
                reduceStatus(state.team[i].thirst, 20);
            }
        }
    } else {
        // Water shortage: apply damage to all characters
        const int shortage = waterNeeded - state.inventory.water;
        state.inventory.water = 0;
        applyDehydrationDamage(state, shortage);
        std::cout << "Water shortage! Everyone suffers from dehydration damage.\n";
    }

    // 4. Update character status for the new day
    const int statusThreshold = 150; // Maximum value for hunger/thirst
    
    for (int i = 0; i < state.teamSize; ++i) {
        if (!state.team[i].alive) continue;

        // Daily increase in hunger and thirst
        state.team[i].hunger += 10;
        state.team[i].thirst += 10;

        // Apply damage if hunger exceeds threshold
        if (state.team[i].hunger > statusThreshold) {
            state.team[i].health -= 20;
            state.team[i].hunger = statusThreshold;
            std::cout << state.team[i].name << " is severely injured by hunger!\n";
        }
        
        // Apply damage if thirst exceeds threshold
        if (state.team[i].thirst > statusThreshold) {
            state.team[i].health -= 20;
            state.team[i].thirst = statusThreshold;
            std::cout << state.team[i].name << " is severely injured by thirst!\n";
        }
    }

    // 5. Update vital status after all changes
    refreshCharacterVitalStatus(state);
}
