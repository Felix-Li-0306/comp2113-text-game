#include "event.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <limits>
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

// Player finds extra food.
void findFood(GameState& state) {
    int gained;
    if (state.difficulty == 1) {
        gained = 3 + (rand() % 4);
        cout << "You uncover a well-stocked emergency cache. Gained " << gained << " food.\n";
    } else if (state.difficulty == 3) {
        gained = 1 + (rand() % 3);
        cout << "You scrape together a small stash. Gained " << gained << " food.\n";
    } else {
        gained = 2 + (rand() % 3);
        cout << "You find a forgotten stash behind loose debris. Gained " << gained << " food.\n";
    }
    state.inventory.food += gained;
}

// Player finds extra water.
void findWater(GameState& state) {
    int gained;
    if (state.difficulty == 1) {
        gained = 3 + (rand() % 4);
        cout << "You tap into a sealed reserve of clean water. Gained " << gained << " water.\n";
    } else if (state.difficulty == 3) {
        gained = 1 + (rand() % 3);
        cout << "You manage to recover a few dusty bottles of water. Gained " << gained << " water.\n";
    } else {
        gained = 2 + (rand() % 3);
        cout << "You locate intact bottled water in the rubble. Gained " << gained << " water.\n";
    }
    // Debug: this event must mutate water inventory, not food inventory.
    state.inventory.water += gained;
}

// Water supply is damaged
void waterLeak(GameState& state) {
    int loss = 3;
    if (state.difficulty == 1) loss = 2;
    if (state.difficulty == 3) loss = 4;
    int lostWater = loseResource(state.inventory.water, loss);
    cout << "A shelter pipe bursts in the dark. Lost " << lostWater << " water.\n";
}

// A character gets sick and loses health
void sickness(GameState& state) {
    int targetIdx = getRandomAliveCharacterIndex(state);
    if (targetIdx != -1) {
        int damage = 20;
        if (state.difficulty == 1) damage = 15;
        if (state.difficulty == 3) damage = 25;
        state.team[targetIdx].health -= damage;
        if (state.team[targetIdx].health < 0) state.team[targetIdx].health = 0;
        if (state.team[targetIdx].health == 0) state.team[targetIdx].alive = false;
        cout << "Stale air and stress take their toll. " << state.team[targetIdx].name << " lost " << damage << " health.\n";
    } else {
        cout << "The air is foul, but no one is left to fall ill.\n";
    }
}
// A character slightly recovers
void minorRecovery(GameState& state) {
    int targetIdx = getRandomAliveCharacterIndex(state);
    if (targetIdx != -1) {
        int recovery = 15;
        if (state.difficulty == 1) recovery = 20;
        if (state.difficulty == 3) recovery = 10;
        state.team[targetIdx].health += recovery;
        if (state.team[targetIdx].health > 100) state.team[targetIdx].health = 100;
        cout << "A rare quiet moment lets " << state.team[targetIdx].name << " recover. Recovered " << recovery << " health.\n";
    }
}

// Raiders attack and steal resources
void raiderAttack(GameState& state) {   // [CHANGED] raiderAttack: expanded decision tree for tool usage.
    cout << "Heavy blows crash against the hatch. Raiders are trying to force their way in.\n";
    bool hadBarricadeOption = (state.inventory.tools >= 2);
    // ----------------------------------------------------------------
    // Case A: player has at least 2 tools — offer the barricade option
    // ----------------------------------------------------------------
    if (state.inventory.tools >= 2) {
        int successChance = 70;
        int foodPenalty = 4;
        int waterPenalty = 3;
        if (state.difficulty == 1) {
            successChance = 80;
            foodPenalty = 2;
            waterPenalty = 2;
        } else if (state.difficulty == 3) {
            successChance = 55;
            foodPenalty = 5;
            waterPenalty = 4;
        }
        cout << "You have " << state.inventory.tools << " tool(s).\n";
        cout << "Use 2 tools to barricade the door and attempt to repel the raiders?\n";
        cout << "(" << successChance << "% chance: drive them off with no resource loss)\n";
        cout << "(" << (100 - successChance) << "% chance: barricade fails — lose "
             << foodPenalty << " food and " << waterPenalty << " water)\n";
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
            if (roll < successChance) {
                // Success: raiders completely repelled
                cout << ">> The barricade holds! The raiders retreat.\n";
                cout << "   No resources lost. (2 tools consumed)\n";
            } else {
                // Failure: barricade broken, heavier penalty
                cout << ">> The barricade gives way! Raiders pour in.\n";
                int fLoss = loseResource(state.inventory.food, foodPenalty);
                int wLoss = loseResource(state.inventory.water, waterPenalty);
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
    int foodPenalty = 4;
    int waterPenalty = 3;
    if (state.difficulty == 1) {
        foodPenalty = 2;
        waterPenalty = 2;
    } else if (state.difficulty == 3) {
        foodPenalty = 5;
        waterPenalty = 4;
    }
    int fLoss = loseResource(state.inventory.food, foodPenalty);
    int wLoss = loseResource(state.inventory.water, waterPenalty); 
    if (hadBarricadeOption) {
        cout << "You chose not to barricade the door.\n";
    } else {
        cout << "You have no effective defence!\n";
    }
    cout << "Raiders raided the shelter! You lost "
        << fLoss << " food and " << wLoss << " water.\n";}

// Player finds a medkit
void findMedkit(GameState& state) {
    state.inventory.medicine += 1;
    cout << "You uncover an unopened medkit in the shelter stores.\n";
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
        {"findAIAgent", 3, findAIAgent},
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
    // Debug: Raiders has its own dedicated tool-choice flow in raiderAttack().
    return (e.name == "Sickness"   ||
            e.name == "Water Leak" );
}

// Trigger a random event with a fixed probability
/* [CHANGED] triggerRandomEvent: added tools mitigation block for negative events.
 When a negative event fires AND player has tools, they are offered a chance
 to spend 1 tool to reduce damage by ~50% (10% chance to fully negate the event).
 Non-negative events and the no-tool case flow through unchanged.
*/
bool triggerRandomEvent(GameState& state) {
    if (eventPool.empty()) {
        std::cerr << "Event pool is empty. Skipping random event.\n";
        return false;
    }
    int threshold = static_cast<int>(state.eventPressure * 100);
    int chance = rand() % 100;

    if (chance < threshold) {
        Event& e = getRandomEvent();

        if (e.effect == nullptr) {
            std::cerr << "No valid event effect available. Skipping event.\n";
            return false;
        }

        std::cout << "\n----------------------------------------\n";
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
                if (rand() % 100 < 10) {
                    cout << ">> Incredible! Thanks to your tools, you completely neutralized the threat!\n";
                    cout << "----------------------------------------\n";
                    return true;
                }

                int foodBefore  = state.inventory.food;
                int waterBefore = state.inventory.water;
                vector<int> healthBefore(state.teamSize);
                vector<bool> aliveBefore(state.teamSize);
                for (int i = 0; i < state.teamSize; ++i) {
                    healthBefore[i] = state.team[i].health;
                    aliveBefore[i]  = state.team[i].alive;
                }

                e.effect(state);

                int foodLost  = foodBefore  - state.inventory.food;
                int waterLost = waterBefore - state.inventory.water;
                int foodSaved = 0;
                int waterSaved = 0;
                if (foodLost > 0) {
                    foodSaved = foodLost / 2;
                    state.inventory.food += foodSaved;
                }
                if (waterLost > 0) {
                    waterSaved = waterLost / 2;
                    state.inventory.water += waterSaved;
                }

                vector<int> healthSaved(state.teamSize, 0);
                for (int i = 0; i < state.teamSize; ++i) {
                    int healthLost = healthBefore[i] - state.team[i].health;
                    if (healthLost > 0) {
                        healthSaved[i] = healthLost / 2;
                        state.team[i].health += healthSaved[i];
                        if (state.team[i].health > 0 && aliveBefore[i]) {
                            state.team[i].alive = true;
                        }
                    }
                }

                cout << ">> The tool helped reduce the impact significantly.\n";
                cout << ">> Thanks to your tools, the following damage was halved:\n";
                if (foodSaved > 0)
                    cout << "     - Food  : +" << foodSaved
                        << " saved (would have lost " << foodLost << ")\n";
                if (waterSaved > 0)
                    cout << "     - Water : +" << waterSaved
                        << " saved (would have lost " << waterLost << ")\n";
                for (int i = 0; i < state.teamSize; ++i) {
                    if (healthSaved[i] > 0)
                        cout << "     - " << state.team[i].name
                            << "'s Health: +" << healthSaved[i] << " saved\n";
                }
            } else {
                e.effect(state);
            }
        } else {
            // [UNCHANGED] Non-negative event or no tools available — apply directly
            e.effect(state);        
        }        
        // ============================================================

        cout << "----------------------------------------\n";
        return true;

    } else {
        std::cout << "\n----------------------------------------\n";
        std::cout << "\n[Event] Nothing happened today.\n";
        std::cout << "----------------------------------------\n";
        return false;
    }
}
