#ifndef SAVE_H
#define SAVE_H

#include "game.h"
#include <string>

// to show all the saves to the player
void displayAllSaves();

// save the game to a designated save with a customized name
bool saveGame(const GameState& state, int save, const std::string& customName);

// read from saves
bool loadGame(GameState& state, int save);

#endif
