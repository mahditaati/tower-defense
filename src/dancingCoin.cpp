#include "dancingCoin.h"
#include "general.h"
#include <iostream>

using namespace std;
using namespace sf;

AnimatedCoin::AnimatedCoin(const string &sheet_path, Vector2f pos, int num_frames, float speed)
    : total_frames(num_frames), current_frame(0), animation_speed(speed), time_since_last_frame(0.f), position(pos)
{
    if (!sprite_sheet.loadFromFile(sheet_path))
        cerr << "Error: Failed to load " << sheet_path << endl;
    coin_sprite.setTexture(sprite_sheet);

    frame_width = sprite_sheet.getSize().x / total_frames;
    frame_height = sprite_sheet.getSize().y;

    coin_sprite.setTextureRect(IntRect(0, 0, frame_width, frame_height));
    coin_sprite.setPosition(position);
    coin_sprite.setScale(1.5f, 1.5f);

    if (!font.loadFromFile(COIN_COUNT_FONT))
        cerr << "Error: Failed to load " << COIN_COUNT_FONT << endl;

    coin_text.setFont(font);
    coin_text.setCharacterSize(HUD_TEXT_SIZE);
    coin_text.setFillColor(Color::Yellow);
    coin_text.setPosition(position.x + frame_width * 1.5f + 10, position.y - 5);

    health_text.setFont(font);
    health_text.setCharacterSize(HUD_TEXT_SIZE);
    health_text.setFillColor(Color::Red);
    health_text.setPosition(position.x, position.y + 30);

    wave_text.setFont(font);
    wave_text.setCharacterSize(HUD_TEXT_SIZE);
    wave_text.setFillColor(Color::White);
    wave_text.setPosition(position.x, position.y + 60);
    wave_text.setString("Get ready");
}

void AnimatedCoin::setCoins(int amount)
{
    coin_text.setString(to_string(amount));
}

void AnimatedCoin::setHealth(int health_value)
{
    health_text.setString("Health: " + to_string(max(health_value, 0)));
}

void AnimatedCoin::setWave(int current_wave, int total_waves)
{
    wave_text.setString("Wave: " + to_string(current_wave) + "/" + to_string(total_waves));
}

void AnimatedCoin::update(float dt)
{
    time_since_last_frame += dt;
    if (time_since_last_frame >= animation_speed)
    {
        time_since_last_frame = 0.f;
        current_frame = (current_frame + 1) % total_frames;
        coin_sprite.setTextureRect(IntRect(current_frame * frame_width, 0, frame_width, frame_height));
    }
}

void AnimatedCoin::draw(RenderWindow &window)
{
    window.draw(coin_sprite);
    window.draw(coin_text);
    window.draw(health_text);
    window.draw(wave_text);
}
