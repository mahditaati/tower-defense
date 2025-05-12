#include "attack.h"
#include "general.h"
#include <SFML/Graphics.hpp>
#include <memory>

using namespace std;

extern const vector<AttackWave> ATTACKING_PLAN;

attackers::attackers(shared_ptr<gameBoard> game_board, vector<Vector2i> drone_path)
{
    board = game_board;
    path = drone_path;
}

void attackers::getPathFromBoard()
{
    path = board->findThePath(board->getStartPoint(), board->getFinishPoint(), path);
}

void attackers::updateDronesPosition(float time){
    for (auto &d : normal_drones)
    {
        d->setDronePosition(time);
    }
    for (auto &d : level_2_drones)
    {
        d->setDronePosition(time);
    }
}

void drone::setDronePosition(float dt)
{
    x += v_x_ * dt;
    y += v_y_ * dt;
}

void attackers::pauseForSeconds(int seconds)
{
    this_thread::sleep_for(chrono::milliseconds(seconds));
}

void attackers::setupAttackWave()
{
    getPathFromBoard();
    srand(time(0));
    static int wave_index = 0;
    if (wave_index >= (int)ATTACKING_PLAN.size())
    {
        cout << "All waves completed!" << endl; // waves are all completed fix the win message
        return;
    }
    const AttackWave &current_wave = ATTACKING_PLAN[wave_index];
    int random_part = current_wave.enemyLaunchGapMs.second - current_wave.enemyLaunchGapMs.first;
    if (current_wave.enemiesCount.find("Normal") != current_wave.enemiesCount.end())
    {
        int normal_count = current_wave.enemiesCount.at("Normal");
        for (int i = 0; i < normal_count; ++i)
        {
            int pause_time = (rand() % random_part) + current_wave.enemyLaunchGapMs.first;
            pauseForSeconds(pause_time);
            createNormalDrone(wave_index);
        }
    }

    if (current_wave.enemiesCount.find("Pregnant") != current_wave.enemiesCount.end())
    {
        int lvl2Count = current_wave.enemiesCount.at("Pregnant");
        for (int i = 0; i < lvl2Count; ++i)
        {
            int pause_time = (rand() % random_part) + current_wave.enemyLaunchGapMs.first;
            pauseForSeconds(pause_time);
            createLvl2Drone(wave_index);
        }
    }

    wave_index++;
}

drone::drone(int x_, int y_, int v_x, int v_y, shared_ptr<gameBoard> board, vector<Vector2i> path) : attackers(board, path)
{
    x = x_, y = y_, v_x_ = v_x, v_y_ = v_y;
}

void drone::setVelocity(int v, char ch)
{
    if (ch == X)
        v_x_ = v;
    else
        v_y_ = v;
}

normalDrone::normalDrone(shared_ptr<gameBoard> board_, vector<Vector2i> drone_path) : drone(board_->getStartPoint().x, board_->getStartPoint().y, 0, 0, board_, drone_path)
{
    health = NORMAL_DRONE_HEALTH;
    takedown_reward = NORMAL_DRONE_TAKEDOWN_REWARD;
    if (!drone_template.loadFromFile(NORMAL_DRONE_TEXTURE_ADDRESS))
        cerr << "Error : filed to load drone picture" << endl;
    game_board = board;
}

lvl2Drone::lvl2Drone(shared_ptr<gameBoard> board_, vector<Vector2i> drone_path) : drone(board_->getStartPoint().x, board_->getStartPoint().y, 0, 0, board_, drone_path)
{
    health = NORMAL_DRONE_HEALTH;
    takedown_reward = NORMAL_DRONE_TAKEDOWN_REWARD;
    if (!drone_template.loadFromFile(NORMAL_DRONE_TEXTURE_ADDRESS))
        cerr << "Error : filed to load drone picture" << endl;
    game_board = board;
}

void attackers::createNormalDrone(int wave_index)
{
    shared_ptr<normalDrone> new_normal_drone = make_shared<normalDrone>(board, path);
    if (path[wave_index].x == path[wave_index + 1].x)
        new_normal_drone->setVelocity(STARTING_VELOCITY, Y);
    else
        new_normal_drone->setVelocity(STARTING_VELOCITY, X);
    normal_drones.push_back(new_normal_drone);
}

void attackers::createLvl2Drone(int wave_index)
{
    shared_ptr<lvl2Drone> new_level_2_drone = make_shared<lvl2Drone>(board, path);
    if (path[wave_index].x == path[wave_index + 1].x)
        new_level_2_drone->setVelocity(STARTING_VELOCITY, Y);
    else
        new_level_2_drone->setVelocity(STARTING_VELOCITY, X);
    level_2_drones.push_back(new_level_2_drone);
}