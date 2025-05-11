#include "general.h"
#include "topLevel.h"
using namespace std;

topLevel::topLevel() : attacker(make_shared<gameBoard>(board)) {}

gameBoard topLevel::getGameBoard()
{
    return board;
}

void topLevel::exitGame()
{
    int current_wave_index = 0;
    Clock wave_clock;
    while (board.getGameWindow()->isOpen())
    {
        Event event;
        while (board.getGameWindow()->pollEvent(event))
        {
            if (event.type == Event::Closed)
            {
                board.getGameWindow()->close();
                return;
            }
        }
        board.getGameWindow()->clear();
        board.drawWindow();
        if (current_wave_index < ATTACKING_PLAN.size() && wave_clock.getElapsedTime().asSeconds() >= WAVE_LAUNCH_GAP_SECS)
        {
            attacker.setupAttackWave();
            current_wave_index++;
            wave_clock.restart();
        }
        board.getGameWindow()->display();
    }
}

void topLevel::game()
{
    board.initializeBoard();
    attacker.setupAttackWave();
    exitGame();
}
