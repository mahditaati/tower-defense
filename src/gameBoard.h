#ifndef GAMEBOARD_H
#define GAMEBOARD_H
#include "general.h"

using namespace std;
using namespace sf;

class gameBoard
{
private:
    int tile_size;
    vector<vector<int>> grid;
    RenderWindow *game_window;
    int grid_width, grid_height;
    vector<Sprite> header_tiles, right_side_tiles;
    map<int, Texture *> map_texture;
    Texture deploy_area_texture, move_area_texture, header_texture, right_panel_texture;

public:
    gameBoard();
    ~gameBoard();
    void initializeBoard();
    int getTileSize();
    void createWindow();
    void drawWindow();
    void createMapTexture();
    void calculateTileSize();
    void setRightSideSprite();
    void createHeader();
    vector<vector<int>> readGridFromFile(string file_address);
    RenderWindow &getGameWindow();
    Vector2i getStartPoint();
    Vector2i getFinishPoint();
    vector<Vector2i> findThePath(Vector2i current, Vector2i finish, vector<Vector2i> &path);
};

#endif
