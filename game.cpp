#include "game.h"

#include <iostream>

using namespace std;

// Stage 1 skeleton requirements:
// - show a main menu
// - support New Game and Quit
// - initialize a basic GameState
// - print daily status
// - run one in-game day
// - check whether the game should stop

void initNewGame(GameState& state) {
    // Gu Xiangyi:
    // initialize GameState, inventory, team, and gameOver
    (void)state;
}

void printDailyStatus(const GameState& state) {
    // Wang Yujin:
    // print day, inventory, and character status clearly
    (void)state;
}

void runOneDay(GameState& state) {
    // Chen Yilin:
    // implement one-day progression with minimal stage-1 logic
    (void)state;
}

bool checkGameOver(const GameState& state) {
    // Zhao Yiwei:
    // return whether the game should stop
    (void)state;
    return false;
}

void cleanupGame(GameState& state) {
    // shared cleanup:
    // release dynamic memory before leaving a game session
    (void)state;
}

void runGame() {
    // Li Zhuofei:
    // build the main menu and overall control flow
    cout << "runGame() is not implemented yet.\n";
}
