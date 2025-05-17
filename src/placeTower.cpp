#include "placeTower.h"
#include <iostream>

PlacementManager::PlacementManager(RenderWindow &win, shared_ptr<gameBoard> b, defendTowerManager &mgr, int initialScore)
    : window(win), board(b), towerManager(mgr), playerScore(initialScore)
{
    towerTextures[TowerType::Normal] = make_shared<Texture>();
    if (!towerTextures[TowerType::Normal]->loadFromFile(NORMAL_TOWER_PICTURE_ADDRESS))
        cerr << "Error: could not load normal tower texture" << endl;

    towerTextures[TowerType::Ice] = make_shared<Texture>();
    if (!towerTextures[TowerType::Ice]->loadFromFile(ICE_TOWER_PICTURE_ADDRESS))
        cerr << "Error: could not load ice tower texture" << endl;

    towerTextures[TowerType::Bomb] = make_shared<Texture>();
    if (!towerTextures[TowerType::Bomb]->loadFromFile(BOMB_TOWER_PICTURE_ADDRESS))
        cerr << "Error: could not load bomb tower texture" << endl;

    rangeCircle.setRadius(0);
    rangeCircle.setFillColor(Color(0, 255, 0, 50));
    rangeCircle.setOutlineColor(Color::Green);
    rangeCircle.setOutlineThickness(1.f);
}

void PlacementManager::selectTower(TowerType type)
{
    if (getTowerCost(type) > playerScore)
    {
        cout << "Not enough score to place tower!" << endl;
        return;
    }
    selectedType = type;
    isPlacing = true;
}

void PlacementManager::update()
{
    if (!isPlacing)
        return;

    Vector2f mousePos = window.mapPixelToCoords(Mouse::getPosition(window));
    Vector2f gridPos = getGridCellCenter(mousePos);
    drawGhostTower(gridPos);
}

void PlacementManager::handleClick(Event &event)
{
    if (!isPlacing || event.type != Event::MouseButtonReleased || event.mouseButton.button != Mouse::Left)
        return;

    Vector2f mousePos = window.mapPixelToCoords(Mouse::getPosition(window));
    Vector2f gridPos = getGridCellCenter(mousePos);

    int gridX = gridPos.x / board->getTileSize();
    int gridY = gridPos.y / board->getTileSize();

    if (canPlaceAt(gridPos))
    {
        switch (selectedType)
        {
        case TowerType::Normal:
            towerManager.createNormalTower(gridPos.x, gridPos.y);
            break;
        case TowerType::Ice:
            towerManager.createIceTower(gridPos.x, gridPos.y);
            break;
        case TowerType::Bomb:
            towerManager.createBombTower(gridPos.x, gridPos.y);
            break;
        }

        playerScore -= getTowerCost(selectedType);
        isPlacing = false;
        selectedType = TowerType::None;
        board->setBuildable(gridX, gridY, false);
    }
}

bool PlacementManager::isPlacingTower() const
{
    return isPlacing;
}

int PlacementManager::getScore() const
{
    return playerScore;
}

void PlacementManager::setScore(int s)
{
    playerScore = s;
}

bool PlacementManager::canPlaceAt(Vector2f pos)
{
    int gx = pos.x / board->getTileSize();
    int gy = pos.y / board->getTileSize();

    return board->isBuildable(gx, gy);
}

void PlacementManager::drawGhostTower(Vector2f pos)
{
    Sprite ghost;
    ghost.setTexture(*getTowerTexture(selectedType));
    ghost.setColor(Color(255, 255, 255, 128));
    ghost.setPosition(pos.x - getTowerTexture(selectedType)->getSize().x / 2, pos.y - getTowerTexture(selectedType)->getSize().y / 2);

    rangeCircle.setRadius(100.f);
    rangeCircle.setOrigin(100.f, 100.f);
    rangeCircle.setPosition(pos);

    if (canPlaceAt(pos))
        rangeCircle.setFillColor(Color(0, 255, 0, 50));
    else
        rangeCircle.setFillColor(Color(255, 0, 0, 50));

    window.draw(rangeCircle);
    window.draw(ghost);
}

int PlacementManager::getTowerCost(TowerType type)
{
    switch (type)
    {
    case TowerType::Normal:
        return 50;
    case TowerType::Ice:
        return 70;
    case TowerType::Bomb:
        return 100;
    default:
        return 0;
    }
}

shared_ptr<Texture> PlacementManager::getTowerTexture(TowerType type)
{
    return towerTextures[type];
}

Vector2f PlacementManager::getGridCellCenter(Vector2f mousePos)
{
    int gx = mousePos.x / board->getTileSize();
    int gy = mousePos.y / board->getTileSize();
    return Vector2f(gx * board->getTileSize() + board->getTileSize() / 2.f, gy * board->getTileSize() + board->getTileSize() / 2.f);
}