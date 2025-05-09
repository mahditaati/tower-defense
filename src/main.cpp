#include "general.h"
#include "main.h"
#include "gameBoard.h" 
// #include "defence.h"
// #include "attack.h"
using namespace std;
using namespace sf;

void exitGame(gameBoard &board){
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
        board.getGameWindow()->display();
    } 
}

int main()
{
    gameBoard board;
    board.initializeBoard();
    exitGame(board);
    return 0;
}
