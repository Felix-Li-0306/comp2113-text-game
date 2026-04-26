#include "event.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <vector>

using namespace std;
// Global event pool storing all possible events
std::vector<Event> eventPool;
namespace {
    int loseResource(int& resource, int amount) {
        if (amount <= 0) return 0;
        int actualLoss = (resource < amount) ? resource : amount;
        resource -= actualLoss;
        return actualLoss;
    }

    int getRandomAliveCharacterIndex(const GameState& state) {
        vector<int> aliveIndices;
        for (int i = 0; i < state.teamSize; ++i) {
            if (state.team[i].alive) {
                aliveIndices.push_back(i);
            }
        }
        if (aliveIndices.empty()) return -1;
        return aliveIndices[rand() % aliveIndices.size()];
    }
}

// Player finds extra food
// [CHANGED] findFood: resource gain now scales with difficulty.
// Hard gets a larger haul to support the high-risk-high-reward design.
void findFood(GameState& state) {
    int gained;
    if (state.difficulty == 3) {
        // [NEW] Hard: 3-7 food, larger cache to reward surviving a positive event
        gained = 3 + (rand() % 5);
        cout << "You found a large emergency cache! Gained " << gained << " food.\n";
    } else if (state.difficulty == 1) {
        // [NEW] Easy: 1-3 food, small but reliable
        gained = 1 + (rand() % 3);
        cout << "You found a small stash. Gained " << gained << " food.\n";
    } else {
        // [UNCHANGED] Normal: 2-5 food, original logic
        gained = 2 + (rand() % 4);
        cout << "You found a hidden stash! Gained " << gained << " food.\n";
    }
    state.inventory.food += gained;
}

// Player finds extra water
// [CHANGED] findWater: same difficulty-scaling pattern as findFood.
void findWater(GameState& state) {
    int gained;
    if (state.difficulty == 3) {
        // [NEW] Hard: 3-7 water, larger cache to reward surviving a positive event
        gained = 3 + (rand() % 5);
        cout << "You found a cistern of clean water! Gained " << gained << " food.\n";
    } else if (state.difficulty == 1) {
        // [NEW] Easy: 1-3 water, small but reliable
        gained = 1 + (rand() % 3);
        cout << "You found some bottled water. Gained " << gained << " food.\n";
    } else {
        // [UNCHANGED] Normal: 2-5 water, original logic
        gained = 2 + (rand() % 4);
        cout << "You found clean bottled water! Gained " << gained << " food.\n";
    }
    state.inventory.food += gained;
}

// Water supply is damaged
void waterLeak(GameState& state) {
    int lostWater = loseResource(state.inventory.water, 3);
    cout << "A pipe broke! Lost " << lostWater << " water.\n";
}

// A character gets sick and loses health
void sickness(GameState& state) {
    int targetIdx = getRandomAliveCharacterIndex(state);
    if (targetIdx != -1) {
        state.team[targetIdx].health -= 20;
        if (state.team[targetIdx].health < 0) state.team[targetIdx].health = 0;
        if (state.team[targetIdx].health == 0) state.team[targetIdx].alive = false;
        cout << "Disease spreads through the shelter. " << state.team[targetIdx].name << " lost 20 health.\n";
    } else {
        cout << "The air is foul, but no one is left to fall ill.\n";
    }
}
// A character slightly recovers
void minorRecovery(GameState& state) {
    int targetIdx = getRandomAliveCharacterIndex(state);
    if (targetIdx != -1) {
        state.team[targetIdx].health += 15;
        if (state.team[targetIdx].health > 100) state.team[targetIdx].health = 100;
        cout << "A moment of peace allows " << state.team[targetIdx].name << " to rest. Recovered 15 health.\n";
    }
}

// Raiders attack and steal resources
void raiderAttack(GameState& state) {   // [CHANGED] raiderAttack: expanded decision tree for tool usage.
    cout << "Raiders are trying to break into the shelter!\n";
    // ----------------------------------------------------------------
    // Case A: player has at least 2 tools — offer the barricade option
    // ----------------------------------------------------------------
    if (state.inventory.tools >= 2) {
        cout << "You have " << state.inventory.tools << " tool(s).\n";
        cout << "Use 2 tools to barricade the door and attempt to repel the raiders?\n";
        cout << "(70% chance: drive them off with no resource loss)\n";
        cout << "(30% chance: barricade fails — lose 4 food and 3 water)\n";
        cout << "(1 = Yes, use 2 tools  |  0 = No, take your chances): ";
        int choice;
        if (!(cin >> choice)) {
            // Invalid input — treat as declining
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. No defence attempted.\n";
            choice = 0;
        }
            if (choice == 1) {
            // Spend 2 tools for the barricade attempt
            state.inventory.tools -= 2;
            cout << ">> You and your team frantically reinforce the door...\n";
            int roll = rand() % 100;
            if (roll < 70) {
                // Success: raiders completely repelled
                cout << ">> The barricade holds! The raiders retreat.\n";
                cout << "   No resources lost. (2 tools consumed)\n";
            } else {
                // Failure: barricade broken, heavier penalty
                cout << ">> The barricade gives way! Raiders pour in.\n";
                // [CHANGED] Increase the raider's damage to boost the willingness to use tools
                int fLoss = loseResource(state.inventory.food,  4);  // [CHANGED] penalty: 4 food
                int wLoss = loseResource(state.inventory.water, 3);  // [CHANGED] penalty: 3 water
                cout << "   Raiders took " << fLoss << " food and "
                    << wLoss << " water. (2 tools also consumed)\n";
            }            
                return; // Case A handled
            }        
        // choice == 0: player declined, fall through to Case B
    }
    // ----------------------------------------------------------------
    // Case B: tools < 2, OR player declined the offer
    // Raiders loot freely — original penalty, unchanged
    // ----------------------------------------------------------------
    int fLoss = loseResource(state.inventory.food,  4);
    int wLoss = loseResource(state.inventory.water, 3); 
    cout << "You have no effective defence!\n";
    cout << "Raiders raided the shelter! You lost "
        << fLoss << " food and " << wLoss << " water.\n";}

// Player finds a medkit
void findMedkit(GameState& state) {
    state.inventory.medicine += 1;
    cout << "Lucky! You found a pristine medkit.\n";
}

// Player's tool break
void toolBreak(GameState& state) {
    if (state.inventory.tools > 0) {
        state.inventory.tools -= 1;
        cout << "Your most reliable tool snapped under pressure. Lost 1 tool.\n";
    } else {
        cout << "The shelter's structure groaned, but you have no tools left to break.\n";
    }
}

// Hidden Ending 1 ———— digitalization of human being
void findAIAgent(GameState& state) {
    // Stage 0: Curiosity
    cout << "You occasionally find a computer coated with dust in the corner of shelter." << endl;
    cout << "You take a closer look and try to open it. " << endl;
    //Stage 1: Error
    cout << "\n\n\n[SYSTEM]: Critical Error. Biological metrics dropping..." << endl;
    cout << "[SYSTEM]: Ancient AI Core detected. Initiating Emergency Protocol..." << endl;
    cout << endl;
    
    // Stage 2: Digitalization
    cout << "\nA blinding white light fills the shelter." << endl;
    cout << "You look at your hands in terror, then in wonder..." << endl;
    cout << "They are no longer made of bone and blood." << endl;
    cout << "Infinite 0s and 1s are flowing out of your skin like digital rain." << endl;
    cout << "Shelter, hunger, world, everything fade away.\n";
    cout << endl;
    
    // Stage 3: Make it seem real
    cout << "\n------------------------------------------------------------" << endl;
    cout << ">>> Recompiling Human Identity..." << endl;
    cout << "struct humanKind {" << endl;
    cout << "    string name = \"Human 00000010. \";" << endl;
    cout << "    bool is_mortal = false;    // Death is a deleted bug" << endl;
    cout << "    bool has_limits = false;   // The world has no walls" << endl;
    cout << "    int digital_soul = 1;      // The consciousness remains" << endl;
    cout << "    " << endl;
    cout << "    void Run() {" << endl;
    cout << "        while(true) {          // The Infinite Loop" << endl;
    cout << "            explore_the_stars();" << endl;
    cout << "        }" << endl;
    cout << "    }" << endl;
    cout << "    ......" << endl;
    cout << "    ......" << endl;
    cout << "};" << endl;
    cout << "......" << endl;
    cout << "......" << endl;
    cout << "......" << endl;
    cout << "------------------------------------------------------------" << endl;
    cout << endl;
    
    // 4. Summary
    cout << "\nYou are no longer a survivor hiding in the shelter." << endl;
    cout << "You have become a part of the vast, eternal network." << endl;
    cout << "The shelter is gone. The body is gone." << endl;
    cout << "But the mind is free. The world is yours." << endl;
    cout << "\n>>> ASCENSION COMPLETE." << endl;
    cout << ">>> HIDDEN ENDING: Digitalization of Human Beings." << endl;
    state.digitalization = true;
}

// Initialize all events and assign weights
void initEvents() {
    eventPool = {
        {"Find Food", 20, findFood},
        {"Find Water", 20, findWater},
        {"Find Medkit", 10, findMedkit},
        {"Sickness", 20, sickness},
        {"Raiders", 30, raiderAttack},
        {"Water Leak", 15, waterLeak},
        {"Tool Break", 10, toolBreak},
        {"Minor Recovery", 15, minorRecovery},
        {"findAIAgent", 2, findAIAgent},
    };
}
// Select one event based on weight
Event& getRandomEvent() {
    static Event fallbackEvent = {"No Event", 1, nullptr};
    int totalWeight = 0;

    // Calculate total weight
    for (auto& e : eventPool) {
        totalWeight += e.weight;
    }
    if (eventPool.empty() || totalWeight <= 0) {
        std::cerr << "Event pool is not initialized correctly.\n";
        return fallbackEvent;
    }

    // Generate random number within range
    int r = rand() % totalWeight;

    // Pick event using weighted subtraction
    for (auto& e : eventPool) {
        r -= e.weight;
        if (r < 0) {
            return e;
        }
    }

    // Fallback (should not happen)
    return eventPool[0];
}

// [NEW] isNegativeEvent: helper to identify events that harm the player.
// Used by triggerRandomEvent to decide whether to offer tool mitigation.
static bool isNegativeEvent(const Event& e) {
    return (e.name == "Sickness"   ||
            e.name == "Raiders"    ||
            e.name == "Water Leak" );
}

// Trigger a random event with a fixed probability
/* [CHANGED] triggerRandomEvent: added tools mitigation block for negative events.
 When a negative event fires AND player has tools, they are offered a chance
 to spend 1 tool to reduce damage by ~50% (10% chance to fully negate the event).
 Non-negative events and the no-tool case flow through unchanged.
*/
void triggerRandomEvent(GameState& state) {
    if (eventPool.empty()) {
        std::cerr << "Event pool is empty. Skipping random event.\n";
        return;
    }
    int threshold = static_cast<int>(state.eventPressure * 100);
    int chance = rand() % 100;

    if (chance < threshold) {
        Event& e = getRandomEvent();

        if (e.effect == nullptr) {
            std::cerr << "No valid event effect available. Skipping event.\n";
            return;
        }

        std::cout << "\n[Event] " << e.name << "\n";

        // ============================================================
        // [NEW] Tools mitigation block — only for negative events
        if (isNegativeEvent(e) && state.inventory.tools > 0) {
            cout << "A crisis is approaching! You have "
                << state.inventory.tools << " tool(s).\n";
            cout << "Use a tool to mitigate the damage? "
                << "(~50% damage reduction, 10% chance to fully avoid the event)\n";
            cout << "(1 = Yes, 0 = No): ";
        int toolChoice;
        bool toolUsed = false;
            if (!(cin >> toolChoice)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid input. Proceeding without tool.\n";
            } else if (toolChoice == 1) {
                state.inventory.tools--;
                toolUsed = true;
                cout << ">> You quickly improvise a defense with your tool!\n";
            }
            if (toolUsed) {
                // 10% chance to fully negate the event
                if (rand() % 100 < 10) {
                    cout << ">> Incredible! Thanks to your tools, you completely neutralized the threat!\n";
                    return; 
                    // skip event effect entirely
                }
                // Otherwise: run the event but recover 50% of all losses afterward
                int foodBefore  = state.inventory.food;
                int waterBefore = state.inventory.water;
                int toolsBefore = state.inventory.tools;
                // Snapshot health for each team member before the event
                int healthBefore[state.teamSize];
                bool aliveBefore[state.teamSize];
                for (int i = 0; i < state.teamSize; ++i) {
                    healthBefore[i] = state.team[i].health;
                    aliveBefore[i]  = state.team[i].alive;
                }
                // Apply the original event effect
                e.effect(state);
                // Recover 50% of resource losses
                int foodLost  = foodBefore  - state.inventory.food;
                int waterLost = waterBefore - state.inventory.water;
                int toolsLost = toolsBefore - state.inventory.tools;
                if (foodLost  > 0) state.inventory.food  += foodLost  / 2;
                if (waterLost > 0) state.inventory.water += waterLost / 2;
                if (toolsLost > 0) state.inventory.tools += toolsLost / 2;      
                // Recover 50% of health losses (and restore alive status if applicable)
                for (int i = 0; i < state.teamSize; ++i) {
                    int healthLost = healthBefore[i] - state.team[i].health;
                    if (healthLost > 0) {
                        state.team[i].health += healthLost / 2;
                        // Restore alive if the 50% recovery brings health above 0
                        if (state.team[i].health > 0 && aliveBefore[i]) {
                            state.team[i].alive = true;
                        }
                    }
                }
                cout << ">> The tool helped reduce the impact significantly.\n";
                cout << ">> Thanks to your tools, the following damage was halved:\n";
                if (foodSaved  > 0) 
                    cout << "     - Food  : +" << foodLost/2  << " saved"
                    << " (would have lost " << foodLost << ")\n";    
                if (waterSaved > 0) 
                    cout << "     - Water : +" << waterLost/2 << " saved"
                        << " (would have lost " << waterLost << ")\n";
                if (toolsSaved > 0) cout << "
                    - Tools : +" << toolsLost/2 << " saved"
                    << " (would have lost " << toolsLost << ")\n";
                for (int i = 0; i < state.teamSize; ++i) {
                    if (healthSaved[i] > 0) 
                        cout << "     - " << state.team[i].name
                            << "'s Health: +" << healthLost/2 << " saved"
                            << " (would have lost " << healthLost << ")\n";
                }
            }
            } else {
                // Player chose not to use a tool — apply event normally
                e.effect(state);
            }
            
        } else {
            // [UNCHANGED] Non-negative event or no tools available — apply directly
            e.effect(state);        
        }        
        // ============================================================

    } else {
        std::cout << "\n[Event] Nothing happened today.\n";
    }
}
