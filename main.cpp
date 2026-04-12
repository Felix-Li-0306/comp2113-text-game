#include "game.h"
#include "event.h"

#include <cstdlib>
#include <ctime>

int main() {
    srand(time(NULL));
    initEvents();
    runGame();
    return 0;
}
