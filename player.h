#ifndef PLAYER_H
#define PLAYER_H

#include "game.h"

void reduceStatus(int& value, int amount);

//Update the status of all surviving characters daily (hunger, thirst, health) and apply the effects of resource consumption
void updateCharactersDaily(GameState& state);

//Calculate the daily consumption of food and water for currently alive characters
int getDailyFoodConsumption(const GameState& state);
int getDailyWaterConsumption(const GameState& state);

//Apply damage to characters due to food/water shortage
void applyStarvationDamage(GameState& state, int foodShortage);
void applyDehydrationDamage(GameState& state, int waterShortage);

//Check and update character life status
void refreshCharacterVitalStatus(GameState& state);

//Check if there are any surviving characters
bool isAnyoneAlive(const GameState& state);

//Choose by the player who to give the medicine to, and call useMedicine if valid
void playerChooseMedicine(GameState& state);

// Use medicine: consume 1 medicine to restore 25 health points to the specified character
// Returns true if used successfully, false if failed (insufficient medicine or invalid character)
bool useMedicine(GameState& state, int characterIndex);

#endif
