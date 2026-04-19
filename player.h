#ifndef PLAYER_H
#define PLAYER_H

#include "game.h"

// ========== Core Character System Functions ==========

/*
  Consumes daily resources (food and water)
  Each alive character consumes 1 unit of food and 1 unit of water per day
  This function only modifies inventory, not character status
 */
void consumeDailyResources(GameState& state);

/*
  Updates team status for one day
  Handles hunger/thirst increase, status improvement from resource consumption, and health changes
  Implemented according to fast-paced version rules
 */
void updateTeamStatusOneDay(GameState& state);

// ========== Health and Status Functions ==========

/*
  Uses medicine to heal a specified character
  Consumes 1 medicine, restores 25 health points, with cap protection
  Returns true if successful, false if failed
 */
bool useMedicine(GameState& state, int characterIndex);

/*
  Interactive function for player to choose medicine usage
  Allows player to select which character to heal
 */
void playerChooseMedicine(GameState& state);

// ========== Utility Functions ==========

/*
  Checks if there's at least one alive character in the team
  Used for game over condition checking
 */
bool isAnyoneAlive(const GameState& state);

/*
  Calculates daily food consumption based on number of alive characters
  Each alive character consumes 1 unit of food per day
 */
int getDailyFoodConsumption(const GameState& state);

/*
  Calculates daily water consumption based on number of alive characters
  Each alive character consumes 1 unit of water per day
 */
int getDailyWaterConsumption(const GameState& state);

/*
  Calculates the number of alive characters
  Helper function to avoid duplicate calculations
 */
int calculateAliveCount(const GameState& state);

/*
  Reduces a status value (hunger/thirst) by a specified amount
  Ensures the value doesn't go below zero
 */
void reduceStatus(int& value, int amount);

#endif
