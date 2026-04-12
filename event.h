#ifndef EVENT_H
#define EVENT_H

#include <string>
#include <vector>
#include "game.h"

// Event structure representing a random shelter event
struct Event {
    std::string name;   // Event name (for display)
    int weight;         // Probability weight (higher = more likely)

    // Function pointer to apply event effect on GameState
    void (*effect)(GameState&);
};

// Initialize all available events (called once at start)
void initEvents();

// Trigger one random event per day (called in game loop)
void triggerRandomEvent(GameState& state);

#endif
