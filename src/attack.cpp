#include "attack.h"
#include "general.h"
#include <SFML/Graphics.hpp>
#include <SFML/System/Vector2.hpp>
#include "topLevel.h"

using namespace std;

extern const vector<AttackWave> ATTACKING_PLAN;

namespace sf
{
    bool operator<(const sf::Vector2<int> &left, const sf::Vector2<int> &right)
    {
        if (left.x != right.x)
        {
            return left.x < right.x;
        }
        return left.y < right.y;
    }
}

void attackers::drawDrones()
{
    for (auto &drone_ : normal_drones)
    {
        Sprite drone_sprite;
        drone_sprite.setTexture(drone_->getDroneTexture());
        drone_sprite.setPosition(drone_->getDronePosition());
        int tile_size = drone_->board->getTileSize();
        drone_sprite.setScale(tile_size * 0.5 / drone_->getDroneTexture().getSize().x, tile_size * 0.5 / drone_->getDroneTexture().getSize().y);
        drone_->board->getGameWindow().draw(drone_sprite);
    }
    for (auto &drone_ : level_2_drones)
    {
        Sprite drone_sprite;
        drone_sprite.setTexture(drone_->getDroneTexture());
        drone_sprite.setPosition(drone_->getDronePosition());
        int tile_size = drone_->board->getTileSize();
        drone_sprite.setScale(tile_size * 0.9 / drone_->getDroneTexture().getSize().x, tile_size * 0.9 / drone_->getDroneTexture().getSize().y);
        drone_->board->getGameWindow().draw(drone_sprite);
    }
}

vector<shared_ptr<drone>> attackers::getAllDrones() {
    vector<shared_ptr<drone>> drones;
    drones.insert(drones.end(), normal_drones.begin(), normal_drones.end());
    drones.insert(drones.end(), level_2_drones.begin(), level_2_drones.end());
    return drones;
}

Vector2f drone::getDronePosition()
{
    float x_ = static_cast<float>(x), y_ = static_cast<float>(y);
    return Vector2f(x_, y_);
}

attackers::attackers(shared_ptr<gameBoard> game_board, vector<Vector2i> drone_path, topLevel *top_level)
{
    board = game_board;
    path = drone_path;
    top_level_pointer = top_level;
}

const Texture &drone::getDroneTexture()
{
    return drone_texture;
}

void attackers::getPathFromBoard()
{
    vector<Vector2i> found_path;
    board->findThePath(board->getStartPoint(), board->getFinishPoint(), found_path);
    path = found_path;
}

void attackers::updateDronesPosition(float time)
{
    for (auto &d : normal_drones)
        d->setDronePosition(time);
    for (auto &d : level_2_drones)
        d->setDronePosition(time);
    for (auto it = normal_drones.begin(); it != normal_drones.end();)
    {
        if ((*it)->isDronePathOver())
        {
            board->decreseHealth(NORMAL_DRONE_DAMAGE);
            it = normal_drones.erase(it);
        }
        else
            it++;
    }
    for (auto it = level_2_drones.begin(); it != level_2_drones.end();)
    {
        if ((*it)->isDronePathOver())
        {
            board->decreseHealth(LVL2_DRONE_DAMAGE);
            it = level_2_drones.erase(it);
        }
        else
            it++;
    }
}

void drone::setLastUpdateTime(float time)
{
    last_updated_time = time;
}

char drone::turnDirection(Vector2i current)
{
    if (v_x_)
    {
        for (vector<Vector2i>::iterator it = path.begin(); it != path.end(); it++)
            if (*it == last_visited_sell && *(++it) == current)
            {
                it++;
                if (it->y == current.y)
                    return 'f';
                else if (it->y == current.y + 1)
                    return 'u';
                else if (it->y == current.y - 1)
                    return 'd';
            }
    }
    else
    {
        for (vector<Vector2i>::iterator it = path.begin(); it != path.end(); it++)
            if (*it == last_visited_sell && *(++it) == current)
            {
                it++;
                if (it->x == current.x)
                    return 'f';
                else if (it->x == current.x + 1)
                    return 'r';
                else if (it->x == current.x - 1)
                    return 'l';
            }
    }
    return 'z';
}

bool lvl2Drone::isDronePathOver()
{
    if (current_cell == board->getFinishPoint())
        if (abs(x - SCREEN_WIDTH) < 0.5f * STARTING_VELOCITY || abs(y - SCREEN_HEIGHT) < 0.5f * STARTING_VELOCITY)
            return true;
    return false;
}

bool normalDrone::isDronePathOver()
{
    if (current_cell == board->getFinishPoint())
        if (abs(x - SCREEN_WIDTH) < STARTING_VELOCITY || abs(y - SCREEN_HEIGHT) < STARTING_VELOCITY)
            return true;
    return false;
}

void drone::setDronePosition(float game_clock_time)
{
    if (last_updated_time == 0)
        setLastUpdateTime(game_clock_time - spawn_clock.getElapsedTime().asSeconds());
    if ((spawn_clock.getElapsedTime().asSeconds() - freeze_time_start) <= freeze_duration)
        return;
    else
        frozen = false;
    x += v_x_ * (game_clock_time - last_updated_time);
    y += v_y_ * (game_clock_time - last_updated_time);
    int current_grid_x = static_cast<int>(x) / board->getTileSize();
    int current_grid_y = static_cast<int>(y) / board->getTileSize() - HEADER_HEIGHT;
    Vector2i current = {current_grid_x, current_grid_y};
    if (current != board->getStartPoint() && current != *path.begin() && current != current_cell)
    {
        last_visited_sell = current_cell;
        current_cell = current;
    }
    if (v_x_ > 0 && (static_cast<int>(x) % board->getTileSize()) > static_cast<int>(board->getTileSize() * 0.55))
    {
        char turn = turnDirection(current);
        if (turn != 'f')
        {
            switch (turn)
            {
            case 'u':
                v_x_ = 0;
                v_y_ = STARTING_VELOCITY;
                break;
            case 'd':
                v_x_ = 0;
                v_y_ = -STARTING_VELOCITY;
                break;
            default:
                break;
            }
        }
    }
    else if (v_x_ < 0 && (static_cast<int>(x) % board->getTileSize()) < static_cast<int>(board->getTileSize() * 0.45))
    {
        char turn = turnDirection(current);
        if (turn != 'f')
        {
            switch (turn)
            {
            case 'u':
                v_x_ = 0;
                v_y_ = STARTING_VELOCITY;
                break;
            case 'd':
                v_x_ = 0;
                v_y_ = -STARTING_VELOCITY;
                break;
            default:
                break;
            }
        }
    }
    else if (v_y_ > 0 && (static_cast<int>(y) % board->getTileSize()) > static_cast<int>(board->getTileSize() * 0.55))
    {
        char turn = turnDirection(current);
        if (turn != 'f')
        {
            switch (turn)
            {
            case 'l':
                v_y_ = 0;
                v_x_ = -STARTING_VELOCITY;
                break;
            case 'r':
                v_y_ = 0;
                v_x_ = STARTING_VELOCITY;
                break;
            default:
                break;
            }
        }
    }
    else if (v_y_ < 0 && (static_cast<int>(y) % board->getTileSize()) < static_cast<int>(board->getTileSize() * 0.45))
    {
        char turn = turnDirection(current);
        if (turn != 'f')
        {
            switch (turn)
            {
            case 'l':
                v_y_ = 0;
                v_x_ = -STARTING_VELOCITY;
                break;
            case 'r':
                v_y_ = 0;
                v_x_ = STARTING_VELOCITY;
                break;
            default:
                break;
            }
        }
    }

    setLastUpdateTime(game_clock_time);
}

void drone::freeze(float duration)
{
    frozen = true;
    freeze_duration = duration;
    freeze_time_start = spawn_clock.getElapsedTime().asSeconds();
}

void attackers::setupAttackWave(Clock &game_clock)
{
    getPathFromBoard();
    srand(time(0));
    Clock wave_clock;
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
        int normal_count = current_wave.enemiesCount.at("Normal"), index = 0;
        int pause_time = (rand() % random_part) + current_wave.enemyLaunchGapMs.first;
        while (index < normal_count)
        {
            top_level_pointer->displayGame();
            if (wave_clock.getElapsedTime().asMilliseconds() > pause_time)
            {
                pause_time = (rand() % random_part) + current_wave.enemyLaunchGapMs.first;
                createNormalDrone(wave_index);
                updateDronesPosition(game_clock.getElapsedTime().asSeconds());
                wave_clock.restart();
                index++;
            }
        }
    }

    if (current_wave.enemiesCount.find("Pregnant") != current_wave.enemiesCount.end())
    {
        int lvl_2_count = current_wave.enemiesCount.at("Pregnant"), index = 0;
        int pause_time = (rand() % random_part) + current_wave.enemyLaunchGapMs.first;
        while (index < lvl_2_count)
        {
            top_level_pointer->displayGame();
            if (wave_clock.getElapsedTime().asMilliseconds() > pause_time)
            {
                pause_time = (rand() % random_part) + current_wave.enemyLaunchGapMs.first;
                createLvl2Drone(wave_index);
                updateDronesPosition(game_clock.getElapsedTime().asSeconds());
                wave_clock.restart();
                index++;
            }
        }
    }
    wave_index++;
}

drone::drone(int x_, int y_, int v_x, int v_y, shared_ptr<gameBoard> board, vector<Vector2i> path, topLevel *topLvl) : attackers(board, path, topLvl)
{
    x = x_, y = y_, v_x_ = v_x, v_y_ = v_y, last_updated_time = 0;
    last_visited_sell = board->getStartPoint();
    current_cell = *path.begin();
    frozen = false;
    freeze_time_start = 0, freeze_duration = 0;
}

void drone::setVelocity(int v, char ch)
{
    if (ch == X)
        v_x_ = v;
    else
        v_y_ = v;
}

normalDrone::normalDrone(shared_ptr<gameBoard> board_, vector<Vector2i> drone_path, topLevel *topLvl) : drone(board_->getStartPoint().x * board_->getTileSize(), (board_->getStartPoint().y + HEADER_HEIGHT) * board_->getTileSize(), 0, 0, board_, drone_path, topLvl)
{
    health = NORMAL_DRONE_HEALTH;
    takedown_reward = NORMAL_DRONE_TAKEDOWN_REWARD;
    if (!drone_texture.loadFromFile(NORMAL_DRONE_TEXTURE_ADDRESS))
        cerr << "Error : filed to load drone picture" << endl;
    game_board = board;
}

lvl2Drone::lvl2Drone(shared_ptr<gameBoard> board_, vector<Vector2i> drone_path, topLevel *topLvl) : drone(board_->getStartPoint().x * board_->getTileSize(), (board_->getStartPoint().y + HEADER_HEIGHT) * board_->getTileSize(), 0, 0, board_, drone_path, topLvl)
{
    health = NORMAL_DRONE_HEALTH;
    takedown_reward = NORMAL_DRONE_TAKEDOWN_REWARD;
    if (!drone_texture.loadFromFile(LVL2_DRONE_TEXTURE_ADDRESS))
        cerr << "Error : filed to load drone picture" << endl;
    game_board = board;
}

void attackers::createNormalDrone(int wave_index)
{
    shared_ptr<normalDrone> new_normal_drone = make_shared<normalDrone>(board, path, top_level_pointer);
    if (board->getStartPoint().x == path[wave_index + 1].x)
        new_normal_drone->setVelocity(STARTING_VELOCITY, Y);
    else
        new_normal_drone->setVelocity(STARTING_VELOCITY, X);
    normal_drones.push_back(new_normal_drone);
}

void attackers::createLvl2Drone(int wave_index)
{
    shared_ptr<lvl2Drone> new_level_2_drone = make_shared<lvl2Drone>(board, path, top_level_pointer);
    if (board->getStartPoint().x == path[wave_index + 1].x)
        new_level_2_drone->setVelocity(STARTING_VELOCITY, Y);
    else
        new_level_2_drone->setVelocity(STARTING_VELOCITY, X);
    level_2_drones.push_back(new_level_2_drone);
}