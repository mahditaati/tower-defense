#include "bullet.h"
#include "attack.h"
#include <cmath>

using namespace std;
using namespace sf;

bullet::bullet(BulletType type_, Vector2f start, shared_ptr<drone> target_, float speed_)
    : type(type_), position(start), target_position(target_->getDronePosition()), target(target_), speed(speed_), arrived(false)
{
}

shared_ptr<drone> bullet::getTarget() const
{
    shared_ptr<drone> current_target = target.lock();
    if (current_target && current_target->isDead())
        return nullptr;
    return current_target;
}

void bullet::update(float dt)
{
    shared_ptr<drone> current_target = getTarget();
    if (current_target)
        target_position = current_target->getDronePosition();
    Vector2f direction = target_position - position;
    float length = sqrt(direction.x * direction.x + direction.y * direction.y);
    float step = speed * dt;
    if (length <= step)
    {
        position = target_position;
        arrived = true;
    }
    else
        position += direction / length * step;
}
