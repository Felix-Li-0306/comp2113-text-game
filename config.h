#ifndef CONFIG_H
#define CONFIG_H

#include "game.h"

struct DifficultyConfig {
	int startFood;
	int startWater;
	int startMedicine;
	int startTools;
	int dayTarget;
	float eventPressure;
};

DifficultyConfig getDifficultyConfig(int difficultyChoice);
void chooseDifficulty(GameState& state);

#endif
