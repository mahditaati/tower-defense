#ifndef ATTACK_H
#define ATTACK_H

#include "general.h"
#include "gameBoard.h"
#include "waveConfigs.h"
#include <SFML/Graphics.hpp>
#include <memory>
#include <cstdlib>
#include <ctime>
#include <chrono>
#include <thread>

using namespace sf;
using namespace std;

class normalDrone;
class lvl2Drone;

class attackers
{
private:
    vector<shared_ptr<normalDrone>> normal_drones;
    vector<shared_ptr<lvl2Drone>> level_2_drones;

protected:
    shared_ptr<gameBoard> board;
    vector<Vector2i> path;

public:
    attackers(shared_ptr<gameBoard> board, vector<Vector2i> drone_path);
    void setupAttackWave();
    void createNormalDrone(int wave_index); // create it shared
    void createLvl2Drone(int wave_index);
    void getPathFromBoard();
    void pauseForSeconds(int seconds);
    void updateDronesPosition(float time);
    void drawDrones();
};

class drone : public attackers
{
protected:
    int x, y;
    int v_x_, v_y_;
    int health, takedown_reward;
    Texture drone_texture;
    shared_ptr<gameBoard> game_board;

public:
    void setDronePosition(float dt);
    Texture getDroneTexture();
    Vector2f getDronePosition();
    drone(int x_, int y_, int v_x, int v_y, shared_ptr<gameBoard> board, vector<Vector2i> path);
    void openTemplate();
    void freeze();
    void move();
    void setVelocity(int v, char ch);
};

class normalDrone : public drone
{
private:
public:
    normalDrone(shared_ptr<gameBoard> board_, vector<Vector2i> drone_path);
    void destroy();
};

class lvl2Drone : public drone
{
private:
public:
    lvl2Drone(shared_ptr<gameBoard> board_, vector<Vector2i> drone_path);
    void destroy();
};

#endif