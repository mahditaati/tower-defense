#include "attack.h"
#include "gameBoard.h"
#include <algorithm>
#include <cmath>
#include <iostream>

using namespace std;
using namespace sf;

drone::drone(const vector<Vector2f> &drone_path, float speed_, const Texture *texture)
    : position(drone_path[0]), path(drone_path), next_cell(1), speed(speed_), freeze_time_left(0), dead(false), drone_texture(texture)
{
}

normalDrone::normalDrone(const vector<Vector2f> &drone_path, float speed_, const Texture *texture)
    : drone(drone_path, speed_, texture)
{
}

lvl2Drone::lvl2Drone(const vector<Vector2f> &drone_path, float speed_, const Texture *texture)
    : drone(drone_path, speed_, texture)
{
}

void drone::update(float dt)
{
    if (freeze_time_left > 0)
    {
        freeze_time_left -= dt;
        return;
    }
    float distance = speed * dt;
    while (distance > 0 && next_cell < path.size())
    {
        Vector2f direction = path[next_cell] - position;
        float length = sqrt(direction.x * direction.x + direction.y * direction.y);
        if (length <= distance)
        {
            position = path[next_cell];
            distance -= length;
            next_cell++;
        }
        else
        {
            position += direction / length * distance;
            distance = 0;
        }
    }
}

void drone::freeze(float duration)
{
    freeze_time_left = duration;
}

void drone::kill()
{
    dead = true;
}

void drone::placeOnPath(Vector2f position_, size_t next_cell_)
{
    position = position_;
    next_cell = next_cell_;
}

void drone::moveBack(float distance)
{
    if (next_cell == 0)
        return;
    Vector2f direction = position - path[next_cell - 1];
    float length = sqrt(direction.x * direction.x + direction.y * direction.y);
    if (length == 0)
        return;
    position -= direction / length * min(distance, length);
}

bool drone::isDronePathOver() const
{
    return next_cell >= path.size();
}

void drone::draw(RenderWindow &window, int tile_size)
{
    Sprite drone_sprite(*drone_texture);
    Vector2u texture_size = drone_texture->getSize();
    drone_sprite.setOrigin(texture_size.x / 2.0f, texture_size.y / 2.0f);
    drone_sprite.setScale(getSize() * tile_size / texture_size.x, getSize() * tile_size / texture_size.y);
    drone_sprite.setPosition(position);
    if (isFrozen())
        drone_sprite.setColor(Color(120, 200, 255));
    window.draw(drone_sprite);
}

attackers::attackers(shared_ptr<gameBoard> game_board)
    : board(game_board), random_engine(random_device{}())
{
    spawn_timer = 0, next_spawn_gap = 0, wave_gap_timer = 0;
    wave_index = 0;
}

void attackers::loadTextures()
{
    if (!normal_drone_texture.loadFromFile(NORMAL_DRONE_TEXTURE_ADDRESS))
        cerr << "Error: Failed to load " << NORMAL_DRONE_TEXTURE_ADDRESS << endl;
    if (!lvl2_drone_texture.loadFromFile(LVL2_DRONE_TEXTURE_ADDRESS))
        cerr << "Error: Failed to load " << LVL2_DRONE_TEXTURE_ADDRESS << endl;
}

void attackers::getPathFromBoard()
{
    path.clear();
    vector<Vector2i> cells = board->findThePath();
    for (auto it = cells.begin(); it != cells.end(); it++)
        path.push_back(board->tileCenter(*it));
}

float attackers::randomLaunchGap()
{
    uniform_int_distribution<int> gap(launch_gap_ms.first, launch_gap_ms.second);
    return gap(random_engine) / 1000.0f;
}

void attackers::startWave()
{
    const AttackWave &wave = ATTACKING_PLAN[wave_index];
    for (auto it = wave.enemiesCount.begin(); it != wave.enemiesCount.end(); it++)
        for (int i = 0; i < it->second; i++)
            spawn_queue.push_back(it->first);
    shuffle(spawn_queue.begin(), spawn_queue.end(), random_engine);
    launch_gap_ms = wave.enemyLaunchGapMs;
    next_spawn_gap = 0;
    spawn_timer = 0;
    wave_index++;
    board->setWave(wave_index, ATTACKING_PLAN.size());
}

shared_ptr<drone> attackers::createDrone(const string &type)
{
    float speed = DRONE_SPEED * board->getTileSize();
    if (type == NORMAL_DRONE_NAME)
        return make_shared<normalDrone>(path, speed, &normal_drone_texture);
    if (type == LVL2_DRONE_NAME)
        return make_shared<lvl2Drone>(path, speed, &lvl2_drone_texture);
    cerr << "Error: unknown drone type " << type << endl;
    return nullptr;
}

void attackers::spawnQueuedDrone()
{
    shared_ptr<drone> new_drone = createDrone(spawn_queue.back());
    spawn_queue.pop_back();
    if (new_drone)
        drones.push_back(new_drone);
    spawn_timer = 0;
    next_spawn_gap = randomLaunchGap();
}

void attackers::update(float dt)
{
    if (!spawn_queue.empty())
    {
        spawn_timer += dt;
        if (spawn_timer >= next_spawn_gap)
            spawnQueuedDrone();
    }
    else if (drones.empty() && wave_index < (int)ATTACKING_PLAN.size())
    {
        wave_gap_timer += dt;
        if (wave_gap_timer >= WAVE_LAUNCH_GAP_SECS)
        {
            wave_gap_timer = 0;
            startWave();
        }
    }
    for (auto &d : drones)
        d->update(dt);
    removeFinishedDrones();
}

void attackers::removeFinishedDrones()
{
    for (auto it = drones.begin(); it != drones.end();)
    {
        if ((*it)->isDead())
            it = drones.erase(it);
        else if ((*it)->isDronePathOver())
        {
            board->updateHealth(-(*it)->getDamage());
            it = drones.erase(it);
        }
        else
            it++;
    }
}

void attackers::killDrone(shared_ptr<drone> target)
{
    if (target->isDead())
        return;
    target->kill();
    board->updateCoins(target->getTakedownReward());
    if (!target->hasChildren())
        return;
    for (int i = 0; i < LVL2_DRONE_CHILDREN; i++)
    {
        shared_ptr<drone> child = createDrone(NORMAL_DRONE_NAME);
        child->placeOnPath(target->getDronePosition(), target->getNextCell());
        child->moveBack(i * CHILD_DRONE_GAP * board->getTileSize());
        drones.push_back(child);
    }
}

void attackers::killDronesAround(Vector2f center, float radius)
{
    vector<shared_ptr<drone>> targets;
    for (auto &d : drones)
    {
        Vector2f distance = d->getDronePosition() - center;
        if (!d->isDead() && distance.x * distance.x + distance.y * distance.y <= radius * radius)
            targets.push_back(d);
    }
    for (auto &target : targets)
        killDrone(target);
}

bool attackers::areAllWavesOver() const
{
    return wave_index == (int)ATTACKING_PLAN.size() && spawn_queue.empty() && drones.empty();
}

void attackers::drawDrones(RenderWindow &window)
{
    for (auto &d : drones)
        d->draw(window, board->getTileSize());
}
