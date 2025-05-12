#include "general.h"
#include "topLevel.h"
using namespace std;

topLevel::topLevel() : attacker(make_shared<gameBoard>(board), {{0, 0}}) {} // check if it is true

gameBoard topLevel::getGameBoard()
{
    return board;
}

void topLevel::runGame()
{
    int current_wave_index = 0;
    Clock wave_clock;
    while (board.getGameWindow().isOpen())
    {
        Event event;
        while (board.getGameWindow().pollEvent(event))
        {
            if (event.type == Event::Closed)
            {
                board.getGameWindow().close();
            }
        }
        board.getGameWindow().clear();
        board.drawWindow();
        attacker.updateDronesPosition(wave_clock.getElapsedTime().asSeconds());
        attacker.drawDrones();
        cout << wave_clock.getElapsedTime().asSeconds() << endl;
        if (current_wave_index < (int)ATTACKING_PLAN.size() && wave_clock.getElapsedTime().asSeconds() >= WAVE_LAUNCH_GAP_SECS)
        {
            attacker.setupAttackWave();
            cout << "wave has been spawned";
            current_wave_index++;
            wave_clock.restart();
        }
        board.getGameWindow().display();
    }
}

void topLevel::game()
{
    board.initializeBoard();
    runGame();
}
