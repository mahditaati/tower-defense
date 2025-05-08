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

const int SCREEN_WIDTH = 1080;
const int SCREEN_HEIGHT = 720;
const int PADDLE_WIDTH = 10;
const int PADDLE_HEIGHT = 100;
const int BALL_SIZE = 10;
const int PADDLE_SPEED = 10;
const int BALL_SPEED = 5;
const int TILE_SIZE = 64;
const string GRID_FILE_ADDRESS = "grid.txt";
const string MOVEABLE_AREA_TILE_ADDRESS = "assets/MoveAreaTile.png";
const string DEPLOYABLE_AREA_TILE_ADDRESS = "assets/deplotAreaTile.png";

#endif