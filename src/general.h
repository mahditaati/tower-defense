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
#include <vector>
#include <string>
#include <map>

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
// const int TILE_SIZE = 64;
const int DEPLOYABLE_AREA = 0;
const int MOVABLE_AREA = 1;
const int START_POINT = 2;
const int FINISH_POINT = 3;
const int HEADER = 4;
const int RIGHT_PANEL = 5;
const int HEADER_HEIGHT = 3;
const int RIGHT_SIDE_PANEL_WIDTH = 3;
const int STARTING_VELOCITY = 50;
const char Y = 'y';
const char X = 'x';
const string GRID_FILE_ADDRESS = "grid.txt";
const string MOVEABLE_AREA_TILE_ADDRESS = "assets/MoveAreaTile.png";
const string DEPLOYABLE_AREA_TILE_ADDRESS = "assets/deplotAreaTile.png";
const string HEADER_PICTURE_ADDRESS = "assets/headerPicture.png";
const string NORMAL_DRONE_TEXTURE_ADDRESS = "assets/NormalDrone.png";
const string LVL2_DRONE_TEXTURE_ADDRESS = "assets/Lvl2Drone.png";
const string RIGHTPANEL_PICTURE_ADDRESS = "assets/rightPanel.png";

#endif