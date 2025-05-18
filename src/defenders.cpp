#include "defenders.h"
#include <iostream>
#include "attack.h"
#include "gameBoard.h"
#include <cmath>
#include <limits>

using namespace std;

defendTowerManager::defendTowerManager(shared_ptr<gameBoard> game_board, attackers *attack)
    : board(game_board), attacker_ref(attack)
{
}

void defendTowerManager::createNormalTower(int x, int y)
{
    shared_ptr<normalTower> tower = make_shared<normalTower>(x, y, board);
    normal_towers.push_back(tower);
    towers.push_back(tower);
}

void defendTowerManager::createIceTower(int x, int y)
{
    shared_ptr<iceTower> tower = make_shared<iceTower>(x, y, board);
    ice_towers.push_back(tower);
    towers.push_back(tower);
}

void defendTowerManager::createBombTower(int x, int y)
{
    shared_ptr<bombTower> tower = make_shared<bombTower>(x, y, board);
    bomb_towers.push_back(tower);
    towers.push_back(tower);
}

void defendTowerManager::drawTowers(RenderWindow &window)
{
    for (const auto &tower : towers)
    {
        Sprite towerSprite;
        towerSprite.setTexture(tower->getTexture());
        towerSprite.setPosition(tower->getX(), tower->getY());
        float tileSize = board->getTileSize();
        towerSprite.setScale(tileSize / towerSprite.getTexture()->getSize().x,
                             tileSize / towerSprite.getTexture()->getSize().y);
        window.draw(towerSprite);
        tower->drawRange(window);
    }
}

defendTower::defendTower(int x_, int y_, shared_ptr<gameBoard> board_)
    : x(x_), y(y_), game_board(board_)
{
}

void defendTower::drawRange(RenderWindow &window)
{
    rangeCircle.setRadius(range);
    rangeCircle.setOrigin(range, range);
    rangeCircle.setPosition(x, y);
    rangeCircle.setFillColor(Color(0, 0, 255, 50));
    rangeCircle.setOutlineColor(Color::Blue);
    rangeCircle.setOutlineThickness(1.f);
    window.draw(rangeCircle);
}

normalTower::normalTower(int x_, int y_, shared_ptr<gameBoard> board_)
    : defendTower(x_, y_, board_)
{
    x = x * board_->getTileSize();
    y = (y + HEADER_HEIGHT) * board_->getTileSize();
    range = 100;
    damage = 10;
    fireRate = 1.0f;
    loadTexture();
}

void normalTower::loadTexture()
{
    if (!tower_texture.loadFromFile(NORMAL_TOWER_PICTURE_ADDRESS))
        cerr << "Error: Failed to load normal tower texture!" << endl;
}

void normalTower::attack()
{
    if (!attacker_ref)
        return;

    const auto &normalDrones = attacker_ref->getNormalDrones();
    const auto &lvl2Drones = attacker_ref->getLvl2Drones();

    shared_ptr<drone> closest_enemy = nullptr;
    float min_distance = std::numeric_limits<float>::max();

    for (const auto &enemy : normalDrones)
    {
        Vector2f enemy_pos = enemy->getDronePosition();
        float dx = enemy_pos.x - x;
        float dy = enemy_pos.y - y;
        float dist = std::sqrt(dx * dx + dy * dy);

        if (dist <= range && dist < min_distance)
        {
            min_distance = dist;
            closest_enemy = enemy;
        }
    }

    for (const auto &enemy : lvl2Drones)
    {
        Vector2f enemy_pos = enemy->getDronePosition();
        float dx = enemy_pos.x - x;
        float dy = enemy_pos.y - y;
        float dist = std::sqrt(dx * dx + dy * dy);

        if (dist <= range && dist < min_distance)
        {
            min_distance = dist;
            closest_enemy = enemy;
        }
    }

    if (closest_enemy != nullptr)
    {
        // closest_enemy->destroy();
    }
}

iceTower::iceTower(int x_, int y_, shared_ptr<gameBoard> board_)
    : defendTower(x_, y_, board_)
{
    x = x * board_->getTileSize();
    y = (y + HEADER_HEIGHT) * board_->getTileSize();
    range = 120;
    damage = 5;
    fireRate = 0.8f;
    loadTexture();
}

void iceTower::loadTexture()
{
    if (!tower_texture.loadFromFile(ICE_TOWER_PICTURE_ADDRESS))
        cerr << "Error: Failed to load ice tower texture!" << endl;
}

void iceTower::attack()
{
    if (!attacker_ref)
        return;

    const auto &normalDrones = attacker_ref->getNormalDrones();
    const auto &lvl2Drones = attacker_ref->getLvl2Drones();

    shared_ptr<drone> closest_enemy = nullptr;
    float min_distance = std::numeric_limits<float>::max();

    for (const auto &enemy : normalDrones)
    {
        if (enemy->isFrozen())
            continue;

        Vector2f enemy_pos = enemy->getDronePosition();
        float dx = enemy_pos.x - x;
        float dy = enemy_pos.y - y;
        float dist = std::sqrt(dx * dx + dy * dy);

        if (dist <= range && dist < min_distance)
        {
            min_distance = dist;
            closest_enemy = enemy;
        }
    }

    for (const auto &enemy : lvl2Drones)
    {
        if (enemy->isFrozen())
            continue;

        Vector2f enemy_pos = enemy->getDronePosition();
        float dx = enemy_pos.x - x;
        float dy = enemy_pos.y - y;
        float dist = std::sqrt(dx * dx + dy * dy);

        if (dist <= range && dist < min_distance)
        {
            min_distance = dist;
            closest_enemy = enemy;
        }
    }

    if (closest_enemy != nullptr)
    {
        closest_enemy->freeze(3.0f);
    }

    // update(dt) for update freezing condition in game loop
}

bombTower::bombTower(int x_, int y_, shared_ptr<gameBoard> board_)
    : defendTower(x_, y_, board_)
{
    x = x * board_->getTileSize();
    y = (y + HEADER_HEIGHT) * board_->getTileSize();
    range = 150;
    damage = 20;
    fireRate = 0.5f;
    loadTexture();
}

void bombTower::loadTexture()
{
    if (!tower_texture.loadFromFile(BOMB_TOWER_PICTURE_ADDRESS))
        cerr << "Error: Failed to load bomb tower texture!" << endl;
}

void bombTower::attack()
{
    if (!attacker_ref)
        return;

    auto drones = attacker_ref->getAllDrones();
    shared_ptr<drone> best_target = nullptr;
    int max_affected = 0;

    float bomb_radius = 50.f;

    for (const auto &target : drones)
    {
        Vector2f target_pos = target->getDronePosition();

        float dx = target_pos.x - x;
        float dy = target_pos.y - y;
        float distance_to_tower = sqrt(dx * dx + dy * dy);

        if (distance_to_tower <= range)
        {
            int affected = 0;

            for (const auto &other : drones)
            {
                Vector2f other_pos = other->getDronePosition();
                float dist = sqrt(pow(other_pos.x - target_pos.x, 2) + pow(other_pos.y - target_pos.y, 2));
                if (dist <= bomb_radius)
                {
                    affected++;
                }
            }

            if (affected > max_affected)
            {
                max_affected = affected;
                best_target = target;
            }
        }
    }

    if (best_target)
    {
        Vector2f best_pos = best_target->getDronePosition();

        for (const auto &other : drones)
        {
            Vector2f pos = other->getDronePosition();
            float dist = sqrt(pow(pos.x - best_pos.x, 2) + pow(pos.y - best_pos.y, 2));
            if (dist <= bomb_radius)
            {
                // other->destroy();
            }
        }
    }
}

void defendTowerManager::addCreatedDrones(vector<shared_ptr<defendTower>> created_towers)
{
    towers = created_towers;
    for (auto &tower : towers)
    {
        tower->setAttackers(attacker_ref);
    }
}