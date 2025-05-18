using namespace std;

#include "dancingCoin.h"
#include "general.h"
#include <sstream>


AnimatedCoin::AnimatedCoin(const string &sheet_path, Vector2f pos, int num_frames, float speed)
    : total_frames(num_frames), current_frame(0), animation_speed(speed), time_since_last_frame(0.f),
      coin_count(0), health(0), position(pos) // Initialize health to 0
{
    sprite_sheet.loadFromFile(sheet_path);
    coin_sprite.setTexture(sprite_sheet);

    frame_width = sprite_sheet.getSize().x / total_frames;
    frame_height = sprite_sheet.getSize().y;

    coin_sprite.setTextureRect(IntRect(0, 0, frame_width, frame_height));
    coin_sprite.setPosition(position);
    coin_sprite.setScale(1.5f, 1.5f);

    font.loadFromFile(COIN_COUNT_FONT);

    // Initialize coin text
    coin_text.setFont(font);
    coin_text.setCharacterSize(24);
    coin_text.setFillColor(Color::Yellow);
    coin_text.setPosition(position.x + frame_width + 10, position.y + 5);
    coin_text.setString("0");

    // Initialize health text
    health_text.setFont(font);
    health_text.setCharacterSize(24);
    health_text.setFillColor(Color::Red);
    health_text.setPosition(position.x + frame_width + 10, position.y + 35); // Position below the coin text
    health_text.setString("Health: 0");
}

void AnimatedCoin::setCoins(int amount)
{
    coin_count = amount;
    coin_text.setString(to_string(coin_count));
}

void AnimatedCoin::setHealth(int health_value)
{
    health = health_value;
    health_text.setString("Health: " + to_string(health));
}

void AnimatedCoin::addCoins(int amount)
{
    coin_count += amount;
    coin_text.setString(to_string(coin_count));
}

void AnimatedCoin::update(float dt)
{
    time_since_last_frame += dt;
    if (time_since_last_frame >= animation_speed)
    {
        time_since_last_frame = 0.f;
        current_frame = (current_frame + 1) % total_frames;
        int left = current_frame * frame_width;
        coin_sprite.setTextureRect(IntRect(left, 0, frame_width, frame_height));
    }
}

void AnimatedCoin::draw(RenderWindow &window)
{
    window.draw(coin_sprite);
    window.draw(coin_text);
    window.draw(health_text); // Draw the health text
}