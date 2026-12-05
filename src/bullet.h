#ifndef BULLET_H
#define BULLET_H

#include <SFML/Graphics.hpp>
#include <memory>

class drone;

enum class BulletType
{
    Normal,
    Ice,
    Bomb
};

class bullet
{
private:
    BulletType type;
    sf::Vector2f position, target_position;
    std::weak_ptr<drone> target;
    float speed;
    bool arrived;

public:
    bullet(BulletType type_, sf::Vector2f start, std::shared_ptr<drone> target_, float speed_);
    void update(float dt);
    bool hasArrived() const { return arrived; }
    BulletType getType() const { return type; }
    sf::Vector2f getPosition() const { return position; }
    std::shared_ptr<drone> getTarget() const;
};

#endif
