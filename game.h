#ifndef GAME_H
#define GAME_H

#include <string>

struct Character {
    std::string name;
    bool alive;
    int hunger;
    int thirst;
    int health;
};

struct Inventory {
    int food;
    int water;
    int medicine;
    int tools;
};

struct GameState {
    int day;
    int targetday;
    Inventory inventory;
    Character* team;
    int teamSize;
    bool gameOver;
};

void runGame();
void initNewGame(GameState& state);
void printDailyStatus(const GameState& state);
void runOneDay(GameState& state);
bool checkGameOver(const GameState& state);
void cleanupGame(GameState& state);

#endif
