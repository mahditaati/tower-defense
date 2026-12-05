#ifndef ATTACK_H
#define ATTACK_H

#include "general.h"
#include "waveConfigs.h"
#include <SFML/Graphics.hpp>
#include <memory>
#include <random>
#include <string>
#include <vector>

class gameBoard;

class drone
{
protected:
    sf::Vector2f position;
    std::vector<sf::Vector2f> path;
    size_t next_cell;
    float speed;
    float freeze_time_left;
    bool dead;
    const sf::Texture *drone_texture;

public:
    drone(const std::vector<sf::Vector2f> &drone_path, float speed_, const sf::Texture *texture);
    virtual ~drone() = default;
    void update(float dt);
    void freeze(float duration);
    void kill();
    void placeOnPath(sf::Vector2f position_, size_t next_cell_);
    void moveBack(float distance);
    bool isFrozen() const { return freeze_time_left > 0; }
    bool isDead() const { return dead; }
    bool isDronePathOver() const;
    sf::Vector2f getDronePosition() const { return position; }
    size_t getNextCell() const { return next_cell; }
    void draw(sf::RenderWindow &window, int tile_size);
    virtual int getTakedownReward() const = 0;
    virtual int getDamage() const = 0;
    virtual float getSize() const = 0;
    virtual bool hasChildren() const { return false; }
};

class normalDrone : public drone
{
public:
    normalDrone(const std::vector<sf::Vector2f> &drone_path, float speed_, const sf::Texture *texture);
    int getTakedownReward() const override { return NORMAL_DRONE_TAKEDOWN_REWARD; }
    int getDamage() const override { return NORMAL_DRONE_DAMAGE; }
    float getSize() const override { return NORMAL_DRONE_SIZE; }
};

class lvl2Drone : public drone
{
public:
    lvl2Drone(const std::vector<sf::Vector2f> &drone_path, float speed_, const sf::Texture *texture);
    int getTakedownReward() const override { return LVL2_DRONE_TAKEDOWN_REWARD; }
    int getDamage() const override { return LVL2_DRONE_DAMAGE; }
    float getSize() const override { return LVL2_DRONE_SIZE; }
    bool hasChildren() const override { return true; }
};

class attackers
{
private:
    std::shared_ptr<gameBoard> board;
    std::vector<sf::Vector2f> path;
    std::vector<std::shared_ptr<drone>> drones;
    sf::Texture normal_drone_texture, lvl2_drone_texture;
    std::vector<std::string> spawn_queue;
    std::pair<int, int> launch_gap_ms;
    float spawn_timer, next_spawn_gap, wave_gap_timer;
    int wave_index;
    std::mt19937 random_engine;

    void startWave();
    void spawnQueuedDrone();
    std::shared_ptr<drone> createDrone(const std::string &type);
    void removeFinishedDrones();
    float randomLaunchGap();

public:
    attackers(std::shared_ptr<gameBoard> game_board);
    void loadTextures();
    void getPathFromBoard();
    void update(float dt);
    void drawDrones(sf::RenderWindow &window);
    const std::vector<std::shared_ptr<drone>> &getAllDrones() const { return drones; }
    void killDrone(std::shared_ptr<drone> target);
    void killDronesAround(sf::Vector2f center, float radius);
    bool areAllWavesOver() const;
    int getWaveNumber() const { return wave_index; }
};

#endif
