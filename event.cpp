#include "event.h"
#include <iostream>
#include <cstdlib>
#include <ctime>

// Global event pool storing all possible events
std::vector<Event> eventPool;
// Player finds extra food
void findFood(GameState& state) {
    std::cout << "You found extra food!\n";
    state.inventory.food += 2;
}

// Water supply is damaged
void waterLeak(GameState& state) {
    std::cout << "Water leaked!\n";
    state.inventory.water = std::max(0, state.inventory.water - 2);
}

// A character gets sick and loses health
void sickness(GameState& state) {
    std::cout << "Someone got sick!\n";

    if (state.team != nullptr && state.teamSize > 0) {
        state.team[0].health = std::max(0, state.team[0].health - 20); // reduce health
    }
}

// Raiders attack and steal resources
void raiderAttack(GameState& state) {
    std::cout << "Raiders attacked!\n";
    state.inventory.food = std::max(0, state.inventory.food - 1);
    state.inventory.water = std::max(0, state.inventory.water - 1);
}

// Player finds a medkit
void findMedkit(GameState& state) {
    std::cout << "Found a medkit!\n";
    state.inventory.medicine += 1;
}
// Initialize all events and assign weights
void initEvents() {
    eventPool = {
        {"Find Food", 30, findFood},
        {"Water Leak", 20, waterLeak},
        {"Sickness", 15, sickness},
        {"Raiders", 20, raiderAttack},
        {"Medkit", 15, findMedkit}
    };

    // Seed random number generator (run once)
    static bool seeded = false;
    if (!seeded) {
        srand(time(0));
        seeded = true;
    }
}
// Select one event based on weight
Event& getRandomEvent() {
    static Event fallbackEvent = {"No Event", 1, nullptr};
    int totalWeight = 0;

    // Calculate total weight
    for (auto& e : eventPool) {
        totalWeight += e.weight;
    }
    if (totalWeight == 0) {
        return eventPool[0]; // fallback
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

    int chance = rand() % 100;

    // 70% chance to trigger an event
    if (chance < 70) {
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
