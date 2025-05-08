#include "gameBoard.h"
#include <SFML/Graphics.hpp>

using namespace std;
using namespace sf;

gameBoard::gameBoard()
{
    gridWidth = 0, gridHeight = 0, tileSize = 0;
    gameWindow = nullptr;
}

gameBoard::~gameBoard()
{
    if (gameWindow)
    {
        delete gameWindow;
    }
}

RenderWindow *gameBoard::getGameWindow() { return gameWindow; }

void gameBoard::initializeBoard()
{
    grid = readGridFromFile(GRID_FILE_ADDRESS);
    gridHeight = grid.size();
    gridWidth = grid[0].size();
    createWindow();
    drawWindow();
}

void gameBoard::createWindow()
{
    if (!deployAreaTexture.loadFromFile(DEPLOYABLE_AREA_TILE_ADDRESS)) {
        cerr << "Error: Failed to load deployable area texture!" << endl;
    }
    if (!moveAreaTexture.loadFromFile(MOVEABLE_AREA_TILE_ADDRESS)) {
        cerr << "Error: Failed to load moveable area texture!" << endl;
    }
    mapTexture[0] = &deployAreaTexture;
    mapTexture[1] = &moveAreaTexture;
    mapTexture[2] = &moveAreaTexture;
    mapTexture[3] = &moveAreaTexture;
    int tileSizeToFitHeight = SCREEN_HEIGHT / gridHeight, tileSizeToFitWidth = SCREEN_WIDTH / gridWidth;
    tileSizeToFitHeight >= tileSizeToFitWidth ? tileSize = tileSizeToFitWidth : tileSize = tileSizeToFitHeight;
    gameWindow = new RenderWindow(VideoMode(tileSize * gridWidth, tileSize * gridHeight), "gameBoard");
    return ;
}

void gameBoard::drawWindow()
{
    for (int y = 0; y < gridHeight; ++y)
    {
        for (int x = 0; x < gridWidth; ++x)
        {
            int tileId = grid[y][x];
            Texture *texture = mapTexture[tileId];
            Sprite tileSprite(*texture);
            tileSprite.setPosition(x * tileSize, y * tileSize);
            gameWindow->draw(tileSprite);
        }
    }
}

vector<vector<int>> gameBoard::readGridFromFile(string FileAdress)
{
    ifstream File(FileAdress);
    vector<vector<int>> grid;
    string line;
    while (getline(File, line))
    {
        vector<int> row;
        int tileId;
        for (char c : line)
        {
            switch (c)
            {
            case '-':
                tileId = 0;
                break;
            case 'O':
                tileId = 1;
                break;
            case 'S':
                tileId = 2;
                break;
            case 'F':
                tileId = 3;
                break;
            default:
                break;
            }
            row.push_back(tileId);
        }
        grid.push_back(row);
    }
    File.close();
    return grid;
}