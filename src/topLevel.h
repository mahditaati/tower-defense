#ifndef TOPLEVEL_H
#define TOPLEVEL_H

#include "general.h"
#include "gameBoard.h"
#include "attack.h"
// #include "defence.h"

class topLevel
{
private:
    gameBoard board;
    attackers attacker;
    //add defence system furtherly
public:
    topLevel();
    gameBoard getGameBoard();
    void exitGame();
    void game();
};

#endif