#ifndef GAMEBOARD_H
#define GAMEBOARD_H
#include "general.h"

using namespace std;
using namespace sf;

class gameBoard
{
private:
    int coins;
    int health;
    int tile_size;
    vector<vector<int>> grid;
    RenderWindow *game_window;
    int grid_width, grid_height;
    vector<Sprite> header_tiles, right_side_tiles;
    map<int, Texture *> map_texture;
    Texture deploy_area_texture, move_area_texture, header_texture, right_panel_texture, bomb_tower_texture, ice_tower_texture, normal_tower_texture;
    Sprite normal_tower_buy_sprite, ice_tower_buy_sprite, bomb_tower_buy_sprite;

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
    void handleMouseClick();
    void addBuyButtons();
    void decreseHealth(int damage);
    void createHeader();
    vector<vector<int>> readGridFromFile(string file_address);
    RenderWindow &getGameWindow();
    Vector2i getStartPoint();
    Vector2i getFinishPoint();
    void findThePath(Vector2i current, Vector2i finish, vector<Vector2i> &path);
};

#endif
