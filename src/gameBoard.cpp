#include "gameBoard.h"
#include "defenders.h"
#include <fstream>
#include <iostream>
#include <stdexcept>

using namespace std;
using namespace sf;

gameBoard::gameBoard()
    : animated_coin(COIN_SPRITE_SHEET_PATH, Vector2f(10, 10))
{
    grid_width = 0, grid_height = 0, tile_size = 0;
    coins = PLAYER_STARTING_BUDGET;
    health = PLAYER_HEALTH;
    selected_tower_type = TowerType::None;
}

RenderWindow &gameBoard::getGameWindow() { return game_window; }

void gameBoard::loadTexture(Texture &texture, const string &file_address)
{
    if (!texture.loadFromFile(file_address))
        cerr << "Error: Failed to load " << file_address << endl;
}

void gameBoard::createHeader()
{
    int textureWidth = header_texture.getSize().x;
    Sprite tile_sprite;
    tile_sprite.setTexture(header_texture);
    float scale = static_cast<float>(tile_size) * (grid_width + RIGHT_SIDE_PANEL_WIDTH) / textureWidth;
    tile_sprite.setScale(scale, scale);
    tile_sprite.setPosition(0, 0);
    header_tiles.push_back(tile_sprite);
}

void gameBoard::setRightSideSprite()
{
    int textureWidth = right_panel_texture.getSize().x;
    int textureHeight = right_panel_texture.getSize().y;
    int startX = (textureWidth / 2) - ((grid_width + RIGHT_SIDE_PANEL_WIDTH) * tile_size / 2);
    int startY = (textureHeight / 2) - (HEADER_HEIGHT * tile_size / 2);
    for (int y = HEADER_HEIGHT; y < grid_height + HEADER_HEIGHT; y++)
    {
        for (int x = grid_width; x < grid_width + RIGHT_SIDE_PANEL_WIDTH; x++)
        {
            Sprite tile_sprite;
            tile_sprite.setTexture(right_panel_texture);
            IntRect texture_rect(startX + x * tile_size, startY + y * tile_size, tile_size, tile_size);
            tile_sprite.setTextureRect(texture_rect);
            tile_sprite.setPosition(static_cast<float>(x * tile_size), static_cast<float>(y * tile_size));
            right_side_tiles.push_back(tile_sprite);
        }
    }
}

void gameBoard::selectTower(TowerType type)
{
    if (coins >= getTowerCost(type))
        selected_tower_type = type;
}

void gameBoard::cancelSelection()
{
    selected_tower_type = TowerType::None;
}

int gameBoard::getTileSize()
{
    return tile_size;
}

int gameBoard::getTowerCost(TowerType type)
{
    if (type == TowerType::Normal)
        return NORMAL_TOWER_COST;
    if (type == TowerType::Ice)
        return ICE_TOWER_COST;
    if (type == TowerType::Bomb)
        return BOMB_TOWER_COST;
    return 0;
}

float gameBoard::getTowerRange(TowerType type)
{
    if (type == TowerType::Normal)
        return NORMAL_TOWER_RANGE * tile_size;
    if (type == TowerType::Ice)
        return ICE_TOWER_RANGE * tile_size;
    if (type == TowerType::Bomb)
        return BOMB_TOWER_RANGE * tile_size;
    return 0;
}

void gameBoard::addBuyButtons()
{
    loadTexture(normal_buy_texture, NORMAL_TOWER_BUY_PNG);
    loadTexture(bomb_buy_texture, BOMB_TOWER_BUY_PNG);
    loadTexture(ice_buy_texture, ICE_TOWER_BUY_PNG);
    loadTexture(tower_textures[TowerType::Normal], NORMAL_TOWER_PICTURE_ADDRESS);
    loadTexture(tower_textures[TowerType::Ice], ICE_TOWER_PICTURE_ADDRESS);
    loadTexture(tower_textures[TowerType::Bomb], BOMB_TOWER_PICTURE_ADDRESS);
    normal_tower_buy_sprite.setTexture(normal_buy_texture);
    bomb_tower_buy_sprite.setTexture(bomb_buy_texture);
    ice_tower_buy_sprite.setTexture(ice_buy_texture);
    float scale = static_cast<float>(tile_size) * (RIGHT_SIDE_PANEL_WIDTH / 2.0f) / normal_buy_texture.getSize().x;
    float button_x = grid_width * tile_size + RIGHT_SIDE_PANEL_WIDTH * tile_size / 4.0f;
    float button_height = normal_buy_texture.getSize().y * scale;
    normal_tower_buy_sprite.setScale(scale, scale);
    bomb_tower_buy_sprite.setScale(scale, scale);
    ice_tower_buy_sprite.setScale(scale, scale);
    normal_tower_buy_sprite.setPosition(button_x, (HEADER_HEIGHT + 1) * tile_size);
    bomb_tower_buy_sprite.setPosition(button_x, (HEADER_HEIGHT + 1) * tile_size + button_height);
    ice_tower_buy_sprite.setPosition(button_x, (HEADER_HEIGHT + 1) * tile_size + 2 * button_height);
}

void gameBoard::initializeBoard()
{
    grid = readGridFromFile(GRID_FILE_ADDRESS);
    grid_height = grid.size();
    grid_width = grid[0].size();
    buildable_grid.resize(grid_height);
    for (int y = 0; y < grid_height; y++)
    {
        buildable_grid[y].resize(grid_width);
        for (int x = 0; x < grid_width; x++)
            buildable_grid[y][x] = (grid[y][x] == DEPLOYABLE_AREA);
    }
    createWindow();
    createHeader();
    addBuyButtons();
    setRightSideSprite();
    animated_coin.setCoins(coins);
    animated_coin.setHealth(health);
}

void gameBoard::updateCoins(int amount)
{
    coins += amount;
    animated_coin.setCoins(coins);
}

void gameBoard::updateHealth(int amount)
{
    health += amount;
    animated_coin.setHealth(health);
}

void gameBoard::setWave(int current_wave, int total_waves)
{
    animated_coin.setWave(current_wave, total_waves);
}

void gameBoard::update(float dt)
{
    animated_coin.update(dt);
    if (selected_tower_type != TowerType::None && coins < getTowerCost(selected_tower_type))
        cancelSelection();
}

bool gameBoard::isBuildable(int x, int y)
{
    if (x < 0 || x >= grid_width || y < 0 || y >= grid_height)
        return false;
    return buildable_grid[y][x];
}

void gameBoard::setBuildable(int x, int y, bool value)
{
    if (x >= 0 && x < grid_width && y >= 0 && y < grid_height)
        buildable_grid[y][x] = value;
}

void gameBoard::drawDeployRange()
{
    if (selected_tower_type == TowerType::None)
        return;
    Vector2i tile_position = mouseToTile(Mouse::getPosition(game_window));
    Vector2f center = tileCenter(tile_position);
    float range = getTowerRange(selected_tower_type);
    CircleShape range_circle(range);
    range_circle.setOrigin(range, range);
    range_circle.setPosition(center);
    if (isBuildable(tile_position.x, tile_position.y))
        range_circle.setFillColor(Color(0, 255, 0, 100));
    else
        range_circle.setFillColor(Color(255, 0, 0, 100));
    game_window.draw(range_circle);

    Texture &texture = tower_textures[selected_tower_type];
    Sprite ghost(texture);
    float scale = TOWER_SIZE * tile_size / max(texture.getSize().x, texture.getSize().y);
    ghost.setOrigin(texture.getSize().x / 2.0f, texture.getSize().y / 2.0f);
    ghost.setScale(scale, scale);
    ghost.setPosition(center);
    ghost.setColor(Color(255, 255, 255, 150));
    game_window.draw(ghost);
}

void gameBoard::handleMouseClick(Vector2i mouse_position)
{
    Vector2f point(static_cast<float>(mouse_position.x), static_cast<float>(mouse_position.y));
    if (normal_tower_buy_sprite.getGlobalBounds().contains(point))
        selectTower(TowerType::Normal);
    else if (bomb_tower_buy_sprite.getGlobalBounds().contains(point))
        selectTower(TowerType::Bomb);
    else if (ice_tower_buy_sprite.getGlobalBounds().contains(point))
        selectTower(TowerType::Ice);
    else if (selected_tower_type != TowerType::None && placeTowerAt(mouse_position))
        selected_tower_type = TowerType::None;
}

Vector2i gameBoard::mouseToTile(Vector2i mouse_pos)
{
    int x = mouse_pos.x / tile_size;
    int y = (mouse_pos.y / tile_size) - HEADER_HEIGHT;
    return Vector2i(x, y);
}

Vector2f gameBoard::tileCenter(Vector2i cell)
{
    return Vector2f((cell.x + 0.5f) * tile_size, (cell.y + HEADER_HEIGHT + 0.5f) * tile_size);
}

shared_ptr<defendTower> gameBoard::createTower(TowerType type, Vector2i cell)
{
    Vector2f center = tileCenter(cell);
    const Texture *texture = &tower_textures[type];
    if (type == TowerType::Normal)
        return make_shared<normalTower>(center, tile_size, texture);
    if (type == TowerType::Ice)
        return make_shared<iceTower>(center, tile_size, texture);
    return make_shared<bombTower>(center, tile_size, texture);
}

bool gameBoard::placeTowerAt(Vector2i mouse_pos)
{
    Vector2i cell = mouseToTile(mouse_pos);
    int cost = getTowerCost(selected_tower_type);
    if (!isBuildable(cell.x, cell.y) || coins < cost)
        return false;
    towers.push_back(createTower(selected_tower_type, cell));
    setBuildable(cell.x, cell.y, false);
    updateCoins(-cost);
    return true;
}

void gameBoard::createWindow()
{
    createMapTexture();
    calculateTileSize();
    VideoMode mode(tile_size * (grid_width + RIGHT_SIDE_PANEL_WIDTH), tile_size * (grid_height + HEADER_HEIGHT));
    game_window.create(mode, GAME_TITLE, Style::Titlebar | Style::Close);
    game_window.setFramerateLimit(FRAME_RATE);
}

void gameBoard::calculateTileSize()
{
    int tile_size_to_fit_height = SCREEN_HEIGHT / (grid_height + HEADER_HEIGHT);
    int tile_size_to_fit_width = SCREEN_WIDTH / (grid_width + RIGHT_SIDE_PANEL_WIDTH);
    tile_size = min(tile_size_to_fit_height, tile_size_to_fit_width);
}

void gameBoard::createMapTexture()
{
    loadTexture(deploy_area_texture, DEPLOYABLE_AREA_TILE_ADDRESS);
    loadTexture(move_area_texture, MOVEABLE_AREA_TILE_ADDRESS);
    loadTexture(header_texture, HEADER_PICTURE_ADDRESS);
    loadTexture(right_panel_texture, RIGHTPANEL_PICTURE_ADDRESS);
    map_texture[DEPLOYABLE_AREA] = &deploy_area_texture;
    map_texture[MOVABLE_AREA] = &move_area_texture;
    map_texture[START_POINT] = &move_area_texture;
    map_texture[FINISH_POINT] = &move_area_texture;
}

void gameBoard::updateBuyButton(Sprite &button, TowerType type)
{
    if (type == selected_tower_type)
        button.setColor(Color(170, 255, 170));
    else if (coins >= getTowerCost(type))
        button.setColor(Color::White);
    else
        button.setColor(Color(80, 80, 80));
}

void gameBoard::drawTowers()
{
    for (auto &tower : towers)
        tower->drawRange(game_window);
    for (auto &tower : towers)
        tower->draw(game_window);
}

void gameBoard::drawWindow()
{
    for (auto &tile : header_tiles)
        game_window.draw(tile);
    for (auto &tile : right_side_tiles)
        game_window.draw(tile);
    for (int y = 0; y < grid_height; y++)
    {
        for (int x = 0; x < grid_width; x++)
        {
            Texture *texture = map_texture[grid[y][x]];
            Sprite tile_sprite(*texture);
            tile_sprite.setScale(static_cast<float>(tile_size) / texture->getSize().x, static_cast<float>(tile_size) / texture->getSize().y);
            tile_sprite.setPosition(x * tile_size, (y + HEADER_HEIGHT) * tile_size);
            game_window.draw(tile_sprite);
        }
    }
    updateBuyButton(normal_tower_buy_sprite, TowerType::Normal);
    updateBuyButton(ice_tower_buy_sprite, TowerType::Ice);
    updateBuyButton(bomb_tower_buy_sprite, TowerType::Bomb);
    game_window.draw(ice_tower_buy_sprite);
    game_window.draw(normal_tower_buy_sprite);
    game_window.draw(bomb_tower_buy_sprite);
    animated_coin.draw(game_window);
    drawTowers();
}

Vector2i gameBoard::getStartPoint()
{
    for (int y = 0; y < grid_height; y++)
        for (int x = 0; x < grid_width; x++)
            if (grid[y][x] == START_POINT)
                return Vector2i(x, y);
    return Vector2i(0, 0);
}

Vector2i gameBoard::getFinishPoint()
{
    for (int y = 0; y < grid_height; y++)
        for (int x = 0; x < grid_width; x++)
            if (grid[y][x] == FINISH_POINT)
                return Vector2i(x, y);
    return Vector2i(0, 0);
}

bool gameBoard::isPathCell(Vector2i cell)
{
    if (cell.x < 0 || cell.x >= grid_width || cell.y < 0 || cell.y >= grid_height)
        return false;
    return grid[cell.y][cell.x] == MOVABLE_AREA || grid[cell.y][cell.x] == FINISH_POINT;
}

vector<Vector2i> gameBoard::findThePath()
{
    vector<Vector2i> directions = {Vector2i(0, 1), Vector2i(1, 0), Vector2i(0, -1), Vector2i(-1, 0)};
    Vector2i finish = getFinishPoint();
    Vector2i previous = getStartPoint();
    Vector2i current = previous;
    vector<Vector2i> path = {current};
    size_t max_length = grid_width * grid_height * directions.size();
    while (current != finish && path.size() <= max_length)
    {
        Vector2i next = current + (current - previous);
        if (current == previous || !isPathCell(next))
        {
            next = current;
            for (auto direction : directions)
            {
                Vector2i neighbor = current + direction;
                if (neighbor != previous && isPathCell(neighbor))
                {
                    next = neighbor;
                    break;
                }
            }
        }
        if (next == current)
            throw runtime_error("Error: the map has no path from S to F");
        previous = current;
        current = next;
        path.push_back(current);
    }
    if (current != finish)
        throw runtime_error("Error: the map has no path from S to F");
    return path;
}

vector<vector<int>> gameBoard::readGridFromFile(const string &file_address)
{
    ifstream file(file_address);
    if (!file)
        throw runtime_error("Error: cannot open " + file_address);
    map<char, int> tile_ids = {{'-', DEPLOYABLE_AREA}, {'O', MOVABLE_AREA}, {'S', START_POINT}, {'F', FINISH_POINT}};
    vector<vector<int>> new_grid;
    int start_count = 0, finish_count = 0;
    string line;
    while (getline(file, line))
    {
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        if (line.empty())
            continue;
        vector<int> row;
        for (char c : line)
        {
            if (tile_ids.find(c) == tile_ids.end())
                throw runtime_error("Error: unknown character in " + file_address);
            row.push_back(tile_ids[c]);
            start_count += (c == 'S');
            finish_count += (c == 'F');
        }
        if (!new_grid.empty() && row.size() != new_grid[0].size())
            throw runtime_error("Error: rows of " + file_address + " have different lengths");
        new_grid.push_back(row);
    }
    if (new_grid.empty() || start_count != 1 || finish_count != 1)
        throw runtime_error("Error: " + file_address + " needs exactly one S and one F");
    return new_grid;
}
