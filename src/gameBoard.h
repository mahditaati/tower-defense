#ifndef GAMEBOARD_H
#define GAMEBOARD_H
#include "general.h"

using namespace std;
using namespace sf;

class gameBoard
{
private:
    int gridWidth;
    int gridHeight;
    int tileSize;
    RenderWindow *gameWindow;
    vector<vector<int>> grid;
    Texture deployAreaTexture, moveAreaTexture;
    map<int, Texture *> mapTexture;
public:
    gameBoard();
    ~gameBoard();
    void initializeBoard();
    void createWindow();
    void drawWindow();
    vector<vector<int>> readGridFromFile(string FileAdress);
    RenderWindow *getGameWindow();
};

#endif
