#ifndef ATTACK_H
#define ATTACK_H

#include "general.h"
#include "gameBoard.h"
#include "waveConfigs.h"
#include <SFML/System/Vector2.hpp>
#include <memory>
#include <cstdlib>
#include <SFML/Graphics.hpp>
#include <ctime>
#include <chrono>
#include <thread>

using namespace sf;
using namespace std;
class topLevel;
class normalDrone;
class lvl2Drone;

class attackers
{
private:
    vector<shared_ptr<normalDrone>> normal_drones;
    vector<shared_ptr<lvl2Drone>> level_2_drones;
    topLevel *top_level_pointer;

protected:
    shared_ptr<gameBoard> board;
    vector<Vector2i> path;

public:
    attackers(shared_ptr<gameBoard> board, vector<Vector2i> drone_path, topLevel *toplvl);
    void setupAttackWave(Clock &game_clock);
    void createNormalDrone(int wave_index);
    void createLvl2Drone(int wave_index);
    void getPathFromBoard();
    void updateDronesPosition(float time);
    void drawDrones();
};

class drone : public attackers
{
protected:
    float x, y;
    float v_x_, v_y_;
    int health, takedown_reward;
    Texture drone_texture;
    shared_ptr<gameBoard> game_board;
    Clock spawn_clock;
    float last_updated_time;
    Vector2i last_visited_sell, current_cell;

public:
    bool isDronePathOver();
    void setDronePosition(float dt);
    const Texture &getDroneTexture();
    Vector2f getDronePosition();
    drone(int x_, int y_, int v_x, int v_y, shared_ptr<gameBoard> board, vector<Vector2i> path, topLevel *topLvl);
    void openTemplate();
    void freeze();
    void move();
    void setVelocity(int v, char ch);
    void setLastUpdateTime(float time);
    char turnDirection(Vector2i current);
};

class normalDrone : public drone
{
private:
public:
    normalDrone(shared_ptr<gameBoard> board_, vector<Vector2i> drone_path, topLevel *topLvl);
    void destroy();
    bool isDronePathOver();
};

class lvl2Drone : public drone
{
private:
public:
    lvl2Drone(shared_ptr<gameBoard> board_, vector<Vector2i> drone_path, topLevel *topLvl);
    void destroy();
    bool isDronePathOver();
};

#endif