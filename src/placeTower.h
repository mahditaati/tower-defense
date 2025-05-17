#ifndef PLACE_TOWER_H
#define PLACE_TOWER_H

#include <SFML/Graphics.hpp>
#include <memory>
#include "defenders.h"
#include "gameBoard.h"
#include <map>

using namespace sf;
using namespace std;

enum class TowerType
{
    None,
    Normal,
    Ice,
    Bomb
};

class PlacementManager
{
private:
    shared_ptr<gameBoard> board;
    defendTowerManager &towerManager;
    RenderWindow &window;

    bool isPlacing = false;
    TowerType selectedType = TowerType::None;
    map<TowerType, shared_ptr<Texture>> towerTextures;
    int playerScore;
    CircleShape rangeCircle;

public:
    PlacementManager(RenderWindow &win, shared_ptr<gameBoard> b, defendTowerManager &mgr, int initialScore);

    void selectTower(TowerType type);
    void update();
    void handleClick(Event &event);
    bool isPlacingTower() const;
    int getScore() const;
    void setScore(int s);

private:
    bool canPlaceAt(Vector2f pos);
    void drawGhostTower(Vector2f pos);
    int getTowerCost(TowerType type);
    shared_ptr<Texture> getTowerTexture(TowerType type);
    Vector2f getGridCellCenter(Vector2f mousePos);
};

#endif