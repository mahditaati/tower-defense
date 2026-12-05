#ifndef GAMEBOARD_H
#define GAMEBOARD_H

#include "general.h"
#include "dancingCoin.h"
#include <SFML/Graphics.hpp>
#include <vector>
#include <map>
#include <memory>
#include <string>

enum class TowerType
{
    None,
    Normal,
    Bomb,
    Ice
};

class defendTower;

class gameBoard
{
private:
    int coins;
    int health;
    AnimatedCoin animated_coin;
    int tile_size;
    int grid_width, grid_height;
    std::vector<std::vector<int>> grid;
    std::vector<std::vector<bool>> buildable_grid;
    sf::RenderWindow game_window;
    std::vector<sf::Sprite> header_tiles, right_side_tiles;
    std::vector<std::shared_ptr<defendTower>> towers;
    TowerType selected_tower_type;
    std::map<int, sf::Texture *> map_texture;
    sf::Texture deploy_area_texture, move_area_texture, header_texture, right_panel_texture;
    sf::Texture normal_buy_texture, ice_buy_texture, bomb_buy_texture;
    std::map<TowerType, sf::Texture> tower_textures;
    sf::Sprite normal_tower_buy_sprite, ice_tower_buy_sprite, bomb_tower_buy_sprite;

    void selectTower(TowerType type);
    bool placeTowerAt(sf::Vector2i mouse_pos);
    std::shared_ptr<defendTower> createTower(TowerType type, sf::Vector2i cell);
    void updateBuyButton(sf::Sprite &button, TowerType type);
    void drawTowers();
    bool isPathCell(sf::Vector2i cell);
    void loadTexture(sf::Texture &texture, const std::string &file_address);

public:
    gameBoard();
    void initializeBoard();
    int getTileSize();
    sf::Vector2i mouseToTile(sf::Vector2i mouse_pos);
    sf::Vector2f tileCenter(sf::Vector2i cell);
    void createWindow();
    void drawWindow();
    void createMapTexture();
    void drawDeployRange();
    void calculateTileSize();
    void setRightSideSprite();
    void handleMouseClick(sf::Vector2i mouse_pos);
    void cancelSelection();
    void addBuyButtons();
    void createHeader();
    const std::vector<std::shared_ptr<defendTower>> &getAllCreatedTowers() const { return towers; }
    std::vector<std::vector<int>> readGridFromFile(const std::string &file_address);
    sf::RenderWindow &getGameWindow();
    sf::Vector2i getStartPoint();
    sf::Vector2i getFinishPoint();
    std::vector<sf::Vector2i> findThePath();
    bool isBuildable(int x, int y);
    void setBuildable(int x, int y, bool value);
    void updateCoins(int amount);
    void updateHealth(int amount);
    void setWave(int current_wave, int total_waves);
    void update(float dt);
    int getCoins() const { return coins; }
    int getHealth() const { return health; }
    int getTowerCost(TowerType type);
    float getTowerRange(TowerType type);
};

#endif
