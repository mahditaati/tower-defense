#ifndef ANIMATED_COIN_H
#define ANIMATED_COIN_H

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

using namespace std;
using namespace sf;

class AnimatedCoin
{
private:
    Texture sprite_sheet;
    Sprite coin_sprite;
    Font font;
    Text coin_text;
    Text health_text;
    int total_frames;
    int current_frame;
    float frame_width;
    float frame_height;
    float animation_speed;
    float time_since_last_frame;
    int coin_count;
    int health;
    Vector2f position;

public:
    AnimatedCoin(const string &sheet_path, Vector2f pos, int num_frames = 14, float speed = 0.1f);
    void setCoins(int amount);
    void addCoins(int amount);
    void setHealth(int health_value);
    void update(float dt);
    void draw(RenderWindow &window);
};

#endif