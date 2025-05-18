#ifndef GAMEBOARD_H
#define GAMEBOARD_H

#include "general.h"
#include "dancingCoin.h"
#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>

using namespace std;
using namespace sf;

enum class TowerType
{
    None,
    Normal,
    Bomb,
    Ice
};
class defendTower;
#include <memory>

class gameBoard : public enable_shared_from_this<gameBoard>
{
private:
    int coins;
    AnimatedCoin animated_coin;
    int health;
    int tile_size;
    vector<vector<int>> grid;
    CircleShape rangeCircle;
    vector<vector<bool>> buildableGrid;
    RenderWindow *game_window;
    int grid_width, grid_height;
    vector<Sprite> header_tiles, right_side_tiles;
    vector<shared_ptr<defendTower>> towers;
    void placeTowerAt(Vector2i mouse_pos);
    TowerType selected_tower_type = TowerType::None;
    void selectTower(TowerType type);
    TowerType getSelectedTowerType() const;
    map<int, Texture *> map_texture;
    Texture deploy_area_texture, move_area_texture, header_texture, right_panel_texture, bomb_tower_texture, ice_tower_texture, normal_tower_texture;
    Sprite normal_tower_buy_sprite, ice_tower_buy_sprite, bomb_tower_buy_sprite;

public:
    gameBoard();
    ~gameBoard();
    void initializeBoard();
    int getTileSize();
    Vector2i mouseToTile(Vector2i mouse_pos);
    void createWindow();
    void drawWindow();
    void createMapTexture();
    void drawDeployRange();
    void calculateTileSize();
    void setRightSideSprite();
    void handleMouseClick();
    void addBuyButtons();
    void decreseHealth(int damage);
    void createHeader();
    vector<shared_ptr<defendTower>> getAllCreatedTowers() {return towers;}
    vector<vector<int>> readGridFromFile(string file_address);
    RenderWindow &getGameWindow();
    Vector2i getStartPoint();
    Vector2i getFinishPoint();
    void findThePath(Vector2i current, Vector2i finish, vector<Vector2i> &path);
    bool isBuildable(int x, int y);
    void setBuildable(int x, int y, bool value);
    void updateCoins(int amount);
    void updateHealth(int amount);
};

#endif
