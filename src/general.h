#ifndef GENERAL_H_
#define GENERAL_H_

#include <string>

const int SCREEN_WIDTH = 1080;
const int SCREEN_HEIGHT = 720;
const int HEADER_HEIGHT = 4;
const int RIGHT_SIDE_PANEL_WIDTH = 3;
const int FRAME_RATE = 60;
const float MAX_FRAME_TIME = 0.1f;

const int DEPLOYABLE_AREA = 0;
const int MOVABLE_AREA = 1;
const int START_POINT = 2;
const int FINISH_POINT = 3;

const int PLAYER_HEALTH = 20;
const int PLAYER_STARTING_BUDGET = 150;

const std::string NORMAL_DRONE_NAME = "Normal";
const std::string LVL2_DRONE_NAME = "Pregnant";
const float DRONE_SPEED = 1.8f;
const int NORMAL_DRONE_TAKEDOWN_REWARD = 5;
const int LVL2_DRONE_TAKEDOWN_REWARD = 12;
const int NORMAL_DRONE_DAMAGE = 1;
const int LVL2_DRONE_DAMAGE = 3;
const float NORMAL_DRONE_SIZE = 0.6f;
const float LVL2_DRONE_SIZE = 0.9f;
const int LVL2_DRONE_CHILDREN = 2;
const float CHILD_DRONE_GAP = 0.35f;

const int NORMAL_TOWER_COST = 50;
const int ICE_TOWER_COST = 80;
const int BOMB_TOWER_COST = 120;
const float NORMAL_TOWER_RANGE = 2.5f;
const float ICE_TOWER_RANGE = 2.2f;
const float BOMB_TOWER_RANGE = 3.0f;
const float NORMAL_TOWER_RELOAD = 0.7f;
const float ICE_TOWER_RELOAD = 1.5f;
const float BOMB_TOWER_RELOAD = 2.2f;
const float TOWER_SIZE = 0.9f;
const float FREEZE_DURATION = 2.0f;
const float BOMB_DAMAGE_RADIUS = 1.2f;

const float BULLET_SPEED = 10.0f;
const float BOMB_SPEED = 6.0f;
const float BULLET_SIZE = 0.3f;
const float BOMB_SIZE = 0.45f;
const int BOMB_SHEET_FRAMES = 9;
const int EXPLOSION_FIRST_FRAME = 3;
const float EXPLOSION_DURATION = 0.4f;

const int HUD_TEXT_SIZE = 24;
const int END_TEXT_SIZE = 64;

const std::string GAME_TITLE = "Tower Defense";
const std::string GRID_FILE_ADDRESS = "grid.txt";
const std::string MOVEABLE_AREA_TILE_ADDRESS = "assets/MoveAreaTile.png";
const std::string DEPLOYABLE_AREA_TILE_ADDRESS = "assets/deployAreaTile.png";
const std::string NORMAL_TOWER_PICTURE_ADDRESS = "assets/normalTower.png";
const std::string ICE_TOWER_PICTURE_ADDRESS = "assets/iceTower.png";
const std::string BOMB_TOWER_PICTURE_ADDRESS = "assets/bombTower.png";
const std::string HEADER_PICTURE_ADDRESS = "assets/headerPicture.png";
const std::string NORMAL_DRONE_TEXTURE_ADDRESS = "assets/NormalDrone.png";
const std::string LVL2_DRONE_TEXTURE_ADDRESS = "assets/Lvl2Drone.png";
const std::string RIGHTPANEL_PICTURE_ADDRESS = "assets/rightPanel.png";
const std::string NORMAL_TOWER_BUY_PNG = "assets/normalTowerBuy.png";
const std::string BOMB_TOWER_BUY_PNG = "assets/bombTowerBuy.png";
const std::string ICE_TOWER_BUY_PNG = "assets/iceTowerBuy.png";
const std::string NORMAL_BULLET_ADDRESS = "assets/normalBullet.png";
const std::string ICE_BULLET_ADDRESS = "assets/iceBullet.png";
const std::string BOMB_SHEET_ADDRESS = "assets/bomb.png";
const std::string COIN_SPRITE_SHEET_PATH = "assets/coin.png";
const std::string COIN_COUNT_FONT = "assets/BigBlueTerm437NerdFont-Regular.ttf";
const std::string MUSIC_ADDRESS = "assets/music.flac";

#endif
