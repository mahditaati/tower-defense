#ifndef ANIMATED_COIN_H
#define ANIMATED_COIN_H

#include <SFML/Graphics.hpp>
#include <string>

class AnimatedCoin
{
private:
    sf::Texture sprite_sheet;
    sf::Sprite coin_sprite;
    sf::Font font;
    sf::Text coin_text;
    sf::Text health_text;
    sf::Text wave_text;
    int total_frames;
    int current_frame;
    int frame_width;
    int frame_height;
    float animation_speed;
    float time_since_last_frame;
    sf::Vector2f position;

public:
    AnimatedCoin(const std::string &sheet_path, sf::Vector2f pos, int num_frames = 14, float speed = 0.1f);
    void setCoins(int amount);
    void setHealth(int health_value);
    void setWave(int current_wave, int total_waves);
    void update(float dt);
    void draw(sf::RenderWindow &window);
};

#endif
