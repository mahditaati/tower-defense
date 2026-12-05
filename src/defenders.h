#ifndef DEFENDERS_H
#define DEFENDERS_H

#include "attack.h"
#include "bullet.h"
#include <SFML/Graphics.hpp>
#include <memory>
#include <vector>

class gameBoard;

class defendTower
{
protected:
    sf::Vector2f position;
    int tile_size;
    float range;
    float reload_time;
    float time_since_shot;
    const sf::Texture *tower_texture;
    sf::CircleShape range_circle;

    bool isInRange(const std::shared_ptr<drone> &target) const;
    float distanceTo(sf::Vector2f point) const;
    std::shared_ptr<drone> findClosestDrone(const std::vector<std::shared_ptr<drone>> &drones, bool skip_frozen) const;

public:
    defendTower(sf::Vector2f position_, int tile_size_, float range_, float reload_time_, const sf::Texture *texture);
    virtual ~defendTower() = default;
    virtual std::shared_ptr<bullet> attack(const std::vector<std::shared_ptr<drone>> &drones) = 0;
    void update(float dt, const std::vector<std::shared_ptr<drone>> &drones, std::vector<std::shared_ptr<bullet>> &bullets);
    void draw(sf::RenderWindow &window);
    void drawRange(sf::RenderWindow &window);
};

class normalTower : public defendTower
{
public:
    normalTower(sf::Vector2f position_, int tile_size_, const sf::Texture *texture);
    std::shared_ptr<bullet> attack(const std::vector<std::shared_ptr<drone>> &drones) override;
};

class iceTower : public defendTower
{
public:
    iceTower(sf::Vector2f position_, int tile_size_, const sf::Texture *texture);
    std::shared_ptr<bullet> attack(const std::vector<std::shared_ptr<drone>> &drones) override;
};

class bombTower : public defendTower
{
public:
    bombTower(sf::Vector2f position_, int tile_size_, const sf::Texture *texture);
    std::shared_ptr<bullet> attack(const std::vector<std::shared_ptr<drone>> &drones) override;
};

struct explosion
{
    sf::Vector2f position;
    float age;
};

class defendTowerManager
{
private:
    std::shared_ptr<gameBoard> board;
    attackers *attacker_ref;
    std::vector<std::shared_ptr<bullet>> bullets;
    std::vector<explosion> explosions;
    sf::Texture normal_bullet_texture, ice_bullet_texture, bomb_texture;

    void hitTarget(const bullet &arrived_bullet);
    void updateBullets(float dt);
    void updateExplosions(float dt);
    void drawBullets(sf::RenderWindow &window);
    void drawExplosions(sf::RenderWindow &window);

public:
    defendTowerManager(std::shared_ptr<gameBoard> game_board, attackers *attack);
    void loadTextures();
    void update(float dt);
    void draw(sf::RenderWindow &window);
};

#endif
