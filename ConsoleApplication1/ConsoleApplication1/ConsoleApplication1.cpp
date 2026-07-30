#include <iostream>
#include <ctime>
#include "Trun.h"

int main()
{
    srand((unsigned)time(NULL));

    Trun game;

    game.StartGame();

    game.Battle();

    return 0;
}

