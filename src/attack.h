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

public:
    attackers(shared_ptr<gameBoard> board);
    void setupAttackWave();
    void createNormalDrone(); // create it shared
    void createLvl2Drone();
    void pauseForSeconds(int seconds);
};

class drone : public attackers
{
protected:
    int x, y;
    int v_x_, v_y_;
    int health, takedown_reward;
    Texture baloon_template;
    shared_ptr<gameBoard> game_board;

public:
    void openTemplate();
    void freeze();
    void move();
};

class normalDrone : public drone
{
private:
public:
    normalDrone();
    void destroy();
};

class lvl2Drone : public drone
{
private:
public:
    lvl2Drone();
    void destroy();
};

#endif