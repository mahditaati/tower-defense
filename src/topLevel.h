#ifndef TOPLEVEL_H
#define TOPLEVEL_H

#include "general.h"
#include "gameBoard.h"
#include "attack.h"
#include "defenders.h"
#include <memory>

class topLevel
{
private:
    shared_ptr<gameBoard> board;
    attackers attacker;
    Clock game_clock;
    defendTowerManager defence_system;
public:
    topLevel();
    shared_ptr<gameBoard> getGameBoard();
    void addTowersToDefender();
    void runGame();
    void game();
    void displayGame();
};

#endif