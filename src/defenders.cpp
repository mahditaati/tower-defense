#include "defenders.h"
#include "gameBoard.h"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <limits>

using namespace std;
using namespace sf;

defendTower::defendTower(Vector2f position_, int tile_size_, float range_, float reload_time_, const Texture *texture)
    : position(position_), tile_size(tile_size_), range(range_ * tile_size_), reload_time(reload_time_),
      time_since_shot(reload_time_), tower_texture(texture)
{
    range_circle.setRadius(range);
    range_circle.setOrigin(range, range);
    range_circle.setPosition(position);
    range_circle.setFillColor(Color(0, 0, 255, 40));
    range_circle.setOutlineColor(Color(0, 0, 255, 120));
    range_circle.setOutlineThickness(1.f);
}

normalTower::normalTower(Vector2f position_, int tile_size_, const Texture *texture)
    : defendTower(position_, tile_size_, NORMAL_TOWER_RANGE, NORMAL_TOWER_RELOAD, texture)
{
}

iceTower::iceTower(Vector2f position_, int tile_size_, const Texture *texture)
    : defendTower(position_, tile_size_, ICE_TOWER_RANGE, ICE_TOWER_RELOAD, texture)
{
}

bombTower::bombTower(Vector2f position_, int tile_size_, const Texture *texture)
    : defendTower(position_, tile_size_, BOMB_TOWER_RANGE, BOMB_TOWER_RELOAD, texture)
{
}

float defendTower::distanceTo(Vector2f point) const
{
    Vector2f difference = point - position;
    return sqrt(difference.x * difference.x + difference.y * difference.y);
}

bool defendTower::isInRange(const shared_ptr<drone> &target) const
{
    return !target->isDead() && distanceTo(target->getDronePosition()) <= range;
}

shared_ptr<drone> defendTower::findClosestDrone(const vector<shared_ptr<drone>> &drones, bool skip_frozen) const
{
    shared_ptr<drone> closest_enemy = nullptr;
    float min_distance = numeric_limits<float>::max();
    for (const auto &enemy : drones)
    {
        if (!isInRange(enemy) || (skip_frozen && enemy->isFrozen()))
            continue;
        float distance = distanceTo(enemy->getDronePosition());
        if (distance < min_distance)
        {
            min_distance = distance;
            closest_enemy = enemy;
        }
    }
    return closest_enemy;
}

void defendTower::update(float dt, const vector<shared_ptr<drone>> &drones, vector<shared_ptr<bullet>> &bullets)
{
    time_since_shot += dt;
    if (time_since_shot < reload_time)
        return;
    shared_ptr<bullet> new_bullet = attack(drones);
    if (new_bullet)
    {
        bullets.push_back(new_bullet);
        time_since_shot = 0;
    }
}

void defendTower::draw(RenderWindow &window)
{
    Sprite tower_sprite(*tower_texture);
    Vector2u texture_size = tower_texture->getSize();
    float scale = TOWER_SIZE * tile_size / max(texture_size.x, texture_size.y);
    tower_sprite.setOrigin(texture_size.x / 2.0f, texture_size.y / 2.0f);
    tower_sprite.setScale(scale, scale);
    tower_sprite.setPosition(position);
    window.draw(tower_sprite);
}

void defendTower::drawRange(RenderWindow &window)
{
    window.draw(range_circle);
}

shared_ptr<bullet> normalTower::attack(const vector<shared_ptr<drone>> &drones)
{
    shared_ptr<drone> target = findClosestDrone(drones, false);
    if (!target)
        return nullptr;
    return make_shared<bullet>(BulletType::Normal, position, target, BULLET_SPEED * tile_size);
}

shared_ptr<bullet> iceTower::attack(const vector<shared_ptr<drone>> &drones)
{
    shared_ptr<drone> target = findClosestDrone(drones, true);
    if (!target)
        return nullptr;
    return make_shared<bullet>(BulletType::Ice, position, target, BULLET_SPEED * tile_size);
}

shared_ptr<bullet> bombTower::attack(const vector<shared_ptr<drone>> &drones)
{
    shared_ptr<drone> best_target = nullptr;
    int max_affected = 0;
    float bomb_radius = BOMB_DAMAGE_RADIUS * tile_size;
    for (const auto &target : drones)
    {
        if (!isInRange(target))
            continue;
        int affected = 0;
        for (const auto &other : drones)
        {
            Vector2f difference = other->getDronePosition() - target->getDronePosition();
            if (!other->isDead() && sqrt(difference.x * difference.x + difference.y * difference.y) <= bomb_radius)
                affected++;
        }
        if (affected > max_affected)
        {
            max_affected = affected;
            best_target = target;
        }
    }
    if (!best_target)
        return nullptr;
    return make_shared<bullet>(BulletType::Bomb, position, best_target, BOMB_SPEED * tile_size);
}

defendTowerManager::defendTowerManager(shared_ptr<gameBoard> game_board, attackers *attack)
    : board(game_board), attacker_ref(attack)
{
}

void defendTowerManager::loadTextures()
{
    if (!normal_bullet_texture.loadFromFile(NORMAL_BULLET_ADDRESS))
        cerr << "Error: Failed to load " << NORMAL_BULLET_ADDRESS << endl;
    if (!ice_bullet_texture.loadFromFile(ICE_BULLET_ADDRESS))
        cerr << "Error: Failed to load " << ICE_BULLET_ADDRESS << endl;
    if (!bomb_texture.loadFromFile(BOMB_SHEET_ADDRESS))
        cerr << "Error: Failed to load " << BOMB_SHEET_ADDRESS << endl;
}

void defendTowerManager::hitTarget(const bullet &arrived_bullet)
{
    shared_ptr<drone> target = arrived_bullet.getTarget();
    if (arrived_bullet.getType() == BulletType::Bomb)
    {
        attacker_ref->killDronesAround(arrived_bullet.getPosition(), BOMB_DAMAGE_RADIUS * board->getTileSize());
        explosions.push_back({arrived_bullet.getPosition(), 0});
    }
    else if (target && arrived_bullet.getType() == BulletType::Ice)
        target->freeze(FREEZE_DURATION);
    else if (target)
        attacker_ref->killDrone(target);
}

void defendTowerManager::updateBullets(float dt)
{
    for (auto it = bullets.begin(); it != bullets.end();)
    {
        (*it)->update(dt);
        if ((*it)->hasArrived())
        {
            hitTarget(**it);
            it = bullets.erase(it);
        }
        else
            it++;
    }
}

void defendTowerManager::updateExplosions(float dt)
{
    for (auto it = explosions.begin(); it != explosions.end();)
    {
        it->age += dt;
        if (it->age >= EXPLOSION_DURATION)
            it = explosions.erase(it);
        else
            it++;
    }
}

void defendTowerManager::update(float dt)
{
    const vector<shared_ptr<defendTower>> &towers = board->getAllCreatedTowers();
    for (auto &tower : towers)
        tower->update(dt, attacker_ref->getAllDrones(), bullets);
    updateBullets(dt);
    updateExplosions(dt);
}

void defendTowerManager::drawBullets(RenderWindow &window)
{
    int tile_size = board->getTileSize();
    int frame_width = bomb_texture.getSize().x / BOMB_SHEET_FRAMES;
    for (auto &b : bullets)
    {
        Sprite bullet_sprite;
        float size = BULLET_SIZE * tile_size;
        if (b->getType() == BulletType::Bomb)
        {
            bullet_sprite.setTexture(bomb_texture);
            bullet_sprite.setTextureRect(IntRect(0, 0, frame_width, bomb_texture.getSize().y));
            size = BOMB_SIZE * tile_size;
        }
        else if (b->getType() == BulletType::Ice)
            bullet_sprite.setTexture(ice_bullet_texture);
        else
            bullet_sprite.setTexture(normal_bullet_texture);
        FloatRect bounds = bullet_sprite.getLocalBounds();
        bullet_sprite.setOrigin(bounds.width / 2, bounds.height / 2);
        bullet_sprite.setScale(size / bounds.width, size / bounds.height);
        bullet_sprite.setPosition(b->getPosition());
        window.draw(bullet_sprite);
    }
}

void defendTowerManager::drawExplosions(RenderWindow &window)
{
    int frame_width = bomb_texture.getSize().x / BOMB_SHEET_FRAMES;
    int frame_height = bomb_texture.getSize().y;
    float size = 2 * BOMB_DAMAGE_RADIUS * board->getTileSize();
    for (auto &e : explosions)
    {
        int frame = EXPLOSION_FIRST_FRAME + e.age / EXPLOSION_DURATION * (BOMB_SHEET_FRAMES - EXPLOSION_FIRST_FRAME);
        frame = min(frame, BOMB_SHEET_FRAMES - 1);
        Sprite explosion_sprite(bomb_texture, IntRect(frame * frame_width, 0, frame_width, frame_height));
        explosion_sprite.setOrigin(frame_width / 2.0f, frame_height / 2.0f);
        explosion_sprite.setScale(size / frame_width, size / frame_height);
        explosion_sprite.setPosition(e.position);
        window.draw(explosion_sprite);
    }
}

void defendTowerManager::draw(RenderWindow &window)
{
    drawBullets(window);
    drawExplosions(window);
}
