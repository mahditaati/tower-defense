#ifndef TOPLEVEL_H
#define TOPLEVEL_H

#include "general.h"
#include "gameBoard.h"
#include "attack.h"
// #include "defence.h"
#include <memory>

class topLevel
{
private:
    shared_ptr<gameBoard> board;
    attackers attacker;
    Clock game_clock;
    // add defence system furtherly
public:
    topLevel();
    shared_ptr<gameBoard> getGameBoard();
    void runGame();
    void game();
    void displayGame();
};

#endif