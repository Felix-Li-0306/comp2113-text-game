#include "event.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <vector>
#include <unistd.h>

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
void findFood(GameState& state) {
    int gained = 2 + (rand() % 4); // Randomly give player 2-5 units of food
    state.inventory.food += gained;
    cout << "You found a hidden stash! Gained " << gained << " food.\n";
}

// Player finds extra water
void findWater(GameState& state) {
    int gained = 2 + (rand() % 4);
    state.inventory.water += gained;
    cout << "You found clean bottled water! Gained " << gained << " water.\n";
}

// Water supply is damaged
void waterLeak(GameState& state) {
    int lostWater = loseResource(state.inventory.water, 2);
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
void raiderAttack(GameState& state) {
    if (state.inventory.tools > 0) {
        state.inventory.tools -= 1;
        cout << "Raiders tried to break in! You used 1 tool to barricade the door and drive them off.\n";
    } else {
        int fLoss = loseResource(state.inventory.food, 2);
        int wLoss = loseResource(state.inventory.water, 2);
        cout << "Raiders raided the shelter! You lost " << fLoss << " food and " << wLoss << " water.\n";
    }
}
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
    sleep(2); 

    // Stage 2: Digitalization
    cout << "\nA blinding white light fills the shelter." << endl;
    cout << "You look at your hands in terror, then in wonder..." << endl;
    cout << "They are no longer made of bone and blood." << endl;
    cout << "Infinite 0s and 1s are flowing out of your skin like digital rain." << endl;
    cout << "Shelter, hunger, world, everything fade away.\n";
    sleep(3); 
    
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
    sleep(3);
    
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
        {"Sickness", 15, sickness},
        {"Raiders", 20, raiderAttack},
        {"Water Leak", 10, waterLeak},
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
// Trigger a random event with a fixed probability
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

        // Apply event effect to game state
        e.effect(state);
    } else {
        std::cout << "\n[Event] Nothing happened today.\n";
    }
}
