#include "general.h"
#include "topLevel.h"
using namespace std;

topLevel::topLevel() 
    : board(make_shared<gameBoard>()), 
      attacker(board, {{0, 0}}, this), 
      defence_system(board, &attacker) {}

shared_ptr<gameBoard> topLevel::getGameBoard()
{
    return board;
}

void topLevel::displayGame()
{
    Event event;
    while (board->getGameWindow().pollEvent(event))
    {
        if (event.type == Event::Closed)
        {
            board->getGameWindow().close();
        }
        else if (event.type == Event::MouseButtonPressed && event.mouseButton.button == Mouse::Left)
        {
            board->handleMouseClick();
        }
    }
    board->getGameWindow().clear();
    board->drawWindow();
    attacker.updateDronesPosition(game_clock.getElapsedTime().asSeconds());
    board->drawDeployRange();
    defence_system.drawTowers(board->getGameWindow());
    attacker.drawDrones();
    board->getGameWindow().display();
}

void topLevel::runGame()
{
    int current_wave_index = 0;
    Clock wave_clock;
    while (board->getGameWindow().isOpen())
    {
        if (current_wave_index < (int)ATTACKING_PLAN.size() && wave_clock.getElapsedTime().asSeconds() >= WAVE_LAUNCH_GAP_SECS)
        {
            attacker.setupAttackWave(game_clock);
            current_wave_index++;
            wave_clock.restart();
        }
        addTowersToDefender();
        displayGame();
    }
}

void topLevel::addTowersToDefender(){
    defence_system.addCreatedDrones(board->getAllCreatedTowers());
}

void topLevel::game()
{
    board->initializeBoard();
    runGame();
}
