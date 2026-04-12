#ifndef EXPLORATION_H
#define EXPLORATION_H

#include "game.h"

// Main function to handle exploration decision in the shelter phase.
// Called once per day (or at configurable intervals) from game.cpp.
void runExplorationDecision(GameState& state);

#endif // EXPLORATION_H
