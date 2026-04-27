#ifndef GAME_H
#define GAME_H

#include <string>

// Character structure to represent each team member
struct Character {
    std::string name;
    bool alive;
    int hunger;
    int thirst;
    int health;
};
// Inventory structure to manage resources
struct Inventory {
    int food;
    int water;
    int medicine;
    int tools;
};

// GameState structure to hold the overall state of the game
struct GameState {
    int day;
    int targetday;
    int difficulty;
    float eventPressure;
    int exploreCooldown;
    bool hadEnoughFoodToday;
    bool hadEnoughWaterToday;
    Inventory inventory;
    Character* team;
    int teamSize;
    bool gameOver;
    bool digitalization;
    bool metaAwakening;
};

// Function declarations
void runGame();
void initNewGame(GameState& state);
void printDailyStatus(const GameState& state);
void runOneDay(GameState& state);
bool checkGameOver(const GameState& state);
void cleanupGame(GameState& state);

// Forward declarations for event and exploration functions
bool triggerRandomEvent(GameState& state);
void runExplorationDecision(GameState& state);

#endif
