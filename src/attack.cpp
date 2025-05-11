#include "attack.h"
#include "general.h"
#include <SFML/Graphics.hpp>
#include <memory>

using namespace std;

extern const vector<AttackWave> ATTACKING_PLAN;

attackers::attackers(shared_ptr<gameBoard> game_board)
{
    board = game_board;
}

void attackers::pauseForSeconds(int seconds) {
    this_thread::sleep_for(chrono::seconds(seconds));
}

void attackers::setupAttackWave()
{
    srand(time(0));
    static int wave_index = 0;
    if (wave_index >= ATTACKING_PLAN.size())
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
            pauseForSeconds((rand() % random_part) + current_wave.enemyLaunchGapMs.first);
            createNormalDrone();
        }
    }
    if (current_wave.enemiesCount.find("Pregnant") != current_wave.enemiesCount.end())
    {
        int lvl2Count = current_wave.enemiesCount.at("Pregnant");
        for (int i = 0; i < lvl2Count; ++i)
        {
            pauseForSeconds((rand() % random_part) + current_wave.enemyLaunchGapMs.first);
            createLvl2Drone();
        }
    }
    wave_index++;
}

normalDrone::normalDrone()
{
    x = board->getStartPoint().x, y = board->getStartPoint().y, v_x_ = 0, v_y_ = 0;
    health = NORMAL_DRONE_HEALTH;
    takedown_reward = NORMAL_DRONE_TAKEDOWN_REWARD;
    if (!baloon_template.loadFromFile(NORMAL_DRONE_TEXTURE_ADDRESS))
        cerr << "Error : filed to load drone picture" << endl;
    game_board = board;
}

lvl2Drone::lvl2Drone()
{
    x = board->getStartPoint().x, y = board->getStartPoint().y, v_x_ = 0, v_y_ = 0;
    health = NORMAL_DRONE_HEALTH;
    takedown_reward = NORMAL_DRONE_TAKEDOWN_REWARD;
    if (!baloon_template.loadFromFile(NORMAL_DRONE_TEXTURE_ADDRESS))
        cerr << "Error : filed to load drone picture" << endl;
    game_board = board;
}

void attackers::createNormalDrone()
{
    shared_ptr<normalDrone> new_normal_drone = make_shared<normalDrone>();
    normal_drones.push_back(new_normal_drone);
}

void attackers::createLvl2Drone()
{
    shared_ptr<lvl2Drone> new_level_2_drone = make_shared<lvl2Drone>();
    level_2_drones.push_back(new_level_2_drone);
}