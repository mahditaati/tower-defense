#ifndef TOPLEVEL_H
#define TOPLEVEL_H

#include "general.h"
#include "gameBoard.h"
#include "attack.h"
#include "defenders.h"
#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <memory>

enum class GameState
{
    Running,
    Won,
    Lost
};

class topLevel
{
private:
    std::shared_ptr<gameBoard> board;
    attackers attacker;
    defendTowerManager defence_system;
    sf::Clock frame_clock;
    sf::Music music;
    sf::Font font;
    GameState state;

    void handleEvents();
    void update(float dt);
    void checkGameOver();
    void displayGame();
    void drawEndScreen();
    void startMusic();

public:
    topLevel();
    void runGame();
    void game();
};

#endif
