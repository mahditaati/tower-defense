#include "topLevel.h"
#include <iostream>

using namespace std;
using namespace sf;

topLevel::topLevel()
    : board(make_shared<gameBoard>()),
      attacker(board),
      defence_system(board, &attacker),
      state(GameState::Running)
{
}

void topLevel::startMusic()
{
    if (!music.openFromFile(MUSIC_ADDRESS))
    {
        cerr << "Error: Failed to load " << MUSIC_ADDRESS << endl;
        return;
    }
    music.setLoop(true);
    music.play();
}

void topLevel::handleEvents()
{
    RenderWindow &window = board->getGameWindow();
    Event event;
    while (window.pollEvent(event))
    {
        if (event.type == Event::Closed)
            window.close();
        else if (state == GameState::Running && event.type == Event::MouseButtonPressed)
        {
            Vector2i mouse_position(event.mouseButton.x, event.mouseButton.y);
            if (event.mouseButton.button == Mouse::Left)
                board->handleMouseClick(mouse_position);
            else if (event.mouseButton.button == Mouse::Right)
                board->cancelSelection();
        }
    }
}

void topLevel::update(float dt)
{
    attacker.update(dt);
    defence_system.update(dt);
    board->update(dt);
    checkGameOver();
}

void topLevel::checkGameOver()
{
    if (board->getHealth() <= 0)
        state = GameState::Lost;
    else if (attacker.areAllWavesOver())
        state = GameState::Won;
    if (state != GameState::Running)
        music.stop();
}

void topLevel::drawEndScreen()
{
    RenderWindow &window = board->getGameWindow();
    Vector2f window_size(window.getSize().x, window.getSize().y);
    RectangleShape shade(window_size);
    shade.setFillColor(Color(0, 0, 0, 170));
    window.draw(shade);

    Text result_text;
    result_text.setFont(font);
    result_text.setCharacterSize(END_TEXT_SIZE);
    if (state == GameState::Won)
    {
        result_text.setString("You Win!");
        result_text.setFillColor(Color::Green);
    }
    else
    {
        result_text.setString("Game Over");
        result_text.setFillColor(Color::Red);
    }
    FloatRect bounds = result_text.getLocalBounds();
    result_text.setOrigin(bounds.left + bounds.width / 2, bounds.top + bounds.height / 2);
    result_text.setPosition(window_size.x / 2, window_size.y / 2);
    window.draw(result_text);
}

void topLevel::displayGame()
{
    RenderWindow &window = board->getGameWindow();
    window.clear();
    board->drawWindow();
    attacker.drawDrones(window);
    defence_system.draw(window);
    board->drawDeployRange();
    if (state != GameState::Running)
        drawEndScreen();
    window.display();
}

void topLevel::runGame()
{
    frame_clock.restart();
    while (board->getGameWindow().isOpen())
    {
        handleEvents();
        float dt = min(frame_clock.restart().asSeconds(), MAX_FRAME_TIME);
        if (state == GameState::Running)
            update(dt);
        displayGame();
    }
}

void topLevel::game()
{
    board->initializeBoard();
    attacker.loadTextures();
    attacker.getPathFromBoard();
    defence_system.loadTextures();
    if (!font.loadFromFile(COIN_COUNT_FONT))
        cerr << "Error: Failed to load " << COIN_COUNT_FONT << endl;
    startMusic();
    runGame();
}
