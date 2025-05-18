#ifndef GENERAL_H_
#define GENERAL_H_

using namespace std;

#include <math.h>
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>
#include <stdlib.h>
#include <iostream>
#include <fstream>
#include <sstream>
#include <memory>
#include <vector>
#include <string>
#include <map>
#include <unordered_map>
const int NORMAL_DRONE_TAKEDOWN_REWARD = 1;
const int LVL2_DRONE_TAKEDOWN_REWARD = 3;
const int NORMAL_DRONE_HEALTH = 1;
const int LVL2_DRONE_HEALTH = 2;
const int PLAYER_HEALTH = 40;
const int PLAYER_STARTING_BUDGET = 600;
const int SCREEN_WIDTH = 1080;
const int SCREEN_HEIGHT = 720;
const int PADDLE_WIDTH = 10;
const int PADDLE_HEIGHT = 100;
const int BALL_SIZE = 10;
const int PADDLE_SPEED = 10;
const int BALL_SPEED = 5;
const int DEPLOYABLE_AREA = 0;
const int MOVABLE_AREA = 1;
const int START_POINT = 2;
const int FINISH_POINT = 3;
const int HEADER = 4;
const int RIGHT_PANEL = 5;
const int HEADER_HEIGHT = 4;
const int RIGHT_SIDE_PANEL_WIDTH = 3;
const int STARTING_VELOCITY = 80;
const int NORMAL_DRONE_DAMAGE = 1;
const int LVL2_DRONE_DAMAGE = 2;
const char Y = 'y';
const char X = 'x';
const string GRID_FILE_ADDRESS = "grid.txt";
const string MOVEABLE_AREA_TILE_ADDRESS = "assets/MoveAreaTile.png";
const string DEPLOYABLE_AREA_TILE_ADDRESS = "assets/deplotAreaTile.png";
const string NORMAL_TOWER_PICTURE_ADDRESS = "assets/normalTower.png";
const string ICE_TOWER_PICTURE_ADDRESS = "assets/iceTower.png";
const string BOMB_TOWER_PICTURE_ADDRESS = "assets/bombTower.png";
const string HEADER_PICTURE_ADDRESS = "assets/headerPicture.png";
const string NORMAL_DRONE_TEXTURE_ADDRESS = "assets/NormalDrone.png";
const string LVL2_DRONE_TEXTURE_ADDRESS = "assets/Lvl2Drone.png";
const string RIGHTPANEL_PICTURE_ADDRESS = "assets/rightPanel.png";
const string NORMAL_TOWER_BUY_PNG = "assets/normalTowerBuy.png";
const string BOMB_TOWER_BUY_PNG = "assets/bombTowerBuy.png";
const string ICE_TOWER_BUY_PNG = "assets/iceTowerBuy.png";
const string COIN_SPRITE_SHEET_PATH = "assets/coin.png";
const string COIN_COUNT_FONT = "assets/BigBlueTerm437NerdFont-Regular.ttf";

#endif