#ifndef DEFENDERS_H
#define DEFENDERS_H

#include <memory>
#include <vector>
#include <SFML/Graphics.hpp>
#include "attack.h"

using namespace sf;
using namespace std;
class gameBoard;

class defendTower
{
protected:
    int x, y;
    float range;
    int damage;
    float fireRate;
    Texture tower_texture;
    CircleShape rangeCircle;
    shared_ptr<gameBoard> game_board;
    attackers *attacker_ref;

public:
    defendTower(int x_, int y_, shared_ptr<gameBoard> board_);
    virtual void attack() = 0;
    virtual void loadTexture() = 0;
    virtual Texture &getTexture() { return tower_texture; }
    virtual int getX() { return x; }
    virtual int getY() { return y; }
    void drawRange(RenderWindow &window);
    virtual ~defendTower() = default;
    void setAttackers(attackers *attackers_ptr) { attacker_ref = attackers_ptr; }
};

class normalTower : public defendTower
{
public:
    normalTower(int x_, int y_, shared_ptr<gameBoard> board_);
    void attack() override;
    void loadTexture() override;
};

class iceTower : public defendTower
{
public:
    iceTower(int x_, int y_, shared_ptr<gameBoard> board_);
    void attack() override;
    void loadTexture() override;
};

class bombTower : public defendTower
{
public:
    bombTower(int x_, int y_, shared_ptr<gameBoard> board_);
    void attack() override;
    void loadTexture() override;
};

class defendTowerManager
{
private:
    shared_ptr<gameBoard> board;
    attackers *attacker_ref;
    vector<shared_ptr<normalTower>> normal_towers;
    vector<shared_ptr<iceTower>> ice_towers;
    vector<shared_ptr<bombTower>> bomb_towers;
    vector<shared_ptr<defendTower>> towers;

public:
    defendTowerManager(shared_ptr<gameBoard> game_board, attackers *attack);
    void createNormalTower(int x, int y);
    void createIceTower(int x, int y);
    void createBombTower(int x, int y);
    void updateTowers();
    void drawTowers(RenderWindow &window);
    void addCreatedDrones(vector<shared_ptr<defendTower>> towers);
    attackers *getAttackers() { return attacker_ref; }
};

#endif
