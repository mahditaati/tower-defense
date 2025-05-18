#include "gameBoard.h"
#include <SFML/Graphics.hpp>
#include "defenders.h"

using namespace std;
using namespace sf;

gameBoard::gameBoard()
    : animated_coin(COIN_SPRITE_SHEET_PATH, Vector2f(10, 10), 6, 0.1f)
{
    grid_width = 0, grid_height = 0, tile_size = 0;
    coins = PLAYER_STARTING_BUDGET;
    health = PLAYER_HEALTH;
    game_window = nullptr;
}

gameBoard::~gameBoard()
{
    if (game_window)
    {
        delete game_window;
    }
}

RenderWindow &gameBoard::getGameWindow() { return *game_window; }

void gameBoard::createHeader()
{
    int textureWidth = header_texture.getSize().x;
    Sprite tile_sprite;
    tile_sprite.setTexture(header_texture);
    tile_sprite.setScale(static_cast<float>(tile_size) * (grid_width + RIGHT_SIDE_PANEL_WIDTH) / textureWidth, static_cast<float>(tile_size) * (grid_width + RIGHT_SIDE_PANEL_WIDTH) / textureWidth);
    tile_sprite.setPosition(0, 0);
    header_tiles.push_back(tile_sprite);
}

void gameBoard::setRightSideSprite()
{
    int textureWidth = right_panel_texture.getSize().x;
    int textureHeight = right_panel_texture.getSize().y;
    int startX = (textureWidth / 2) - ((grid_width + RIGHT_SIDE_PANEL_WIDTH) * tile_size / 2);
    int startY = (textureHeight / 2) - (HEADER_HEIGHT * tile_size / 2);
    for (unsigned int y = HEADER_HEIGHT; y < static_cast<unsigned int>(grid_height + HEADER_HEIGHT); ++y)
    {
        for (unsigned int x = grid_width; x < static_cast<unsigned int>(grid_width + RIGHT_SIDE_PANEL_WIDTH); ++x)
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
    selected_tower_type = type;
}

TowerType gameBoard::getSelectedTowerType() const
{
    return selected_tower_type;
}

int gameBoard::getTileSize()
{
    return tile_size;
}

void gameBoard::addBuyButtons()
{
    if (!normal_tower_texture.loadFromFile(NORMAL_TOWER_BUY_PNG))
        cerr << "Error: Failed to load normal buy texture!" << endl;
    if (!bomb_tower_texture.loadFromFile(BOMB_TOWER_BUY_PNG))
        cerr << "Error: Failed to load bomb buy texture!" << endl;
    if (!ice_tower_texture.loadFromFile(ICE_TOWER_BUY_PNG))
        cerr << "Error: Failed to load ice buy texture!" << endl;
    normal_tower_buy_sprite.setTexture(normal_tower_texture);
    bomb_tower_buy_sprite.setTexture(bomb_tower_texture);
    ice_tower_buy_sprite.setTexture(ice_tower_texture);
    float scale = static_cast<float>(tile_size) * (RIGHT_SIDE_PANEL_WIDTH / 2.0f) / normal_tower_texture.getSize().x;
    normal_tower_buy_sprite.setScale(scale, scale);
    bomb_tower_buy_sprite.setScale(scale, scale);
    ice_tower_buy_sprite.setScale(scale, scale);
    normal_tower_buy_sprite.setPosition((grid_width)*tile_size + RIGHT_SIDE_PANEL_WIDTH * tile_size / 4, (HEADER_HEIGHT + 1) * tile_size);
    bomb_tower_buy_sprite.setPosition((grid_width)*tile_size + RIGHT_SIDE_PANEL_WIDTH * tile_size / 4, (HEADER_HEIGHT + 1) * tile_size + (normal_tower_texture.getSize().y * scale));
    ice_tower_buy_sprite.setPosition((grid_width)*tile_size + RIGHT_SIDE_PANEL_WIDTH * tile_size / 4, (HEADER_HEIGHT + 1) * tile_size + (normal_tower_texture.getSize().y * scale) + (ice_tower_texture.getSize().y * scale));
}

void gameBoard::initializeBoard()
{
    grid = readGridFromFile(GRID_FILE_ADDRESS);
    grid_height = grid.size();
    grid_width = grid[0].size();
    buildableGrid.resize(grid_height);
    for (int y = 0; y < grid_height; ++y)
    {
        buildableGrid[y].resize(grid_width);
        for (int x = 0; x < grid_width; ++x)
            buildableGrid[y][x] = (grid[y][x] == DEPLOYABLE_AREA);
    }
    createWindow();
    createHeader();
    addBuyButtons();
    setRightSideSprite();
    drawWindow();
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

bool gameBoard::isBuildable(int x, int y){
    if (x < 0 || x >= grid_width || y < 0 || y >= grid_height)
        return false;
    return buildableGrid[y][x];
}

void gameBoard::setBuildable(int x, int y, bool value)
{
    if (x >= 0 && x < grid_width && y >= 0 && y < grid_height)
        buildableGrid[y][x] = value;
}

void gameBoard::drawDeployRange()
{
    if (selected_tower_type == TowerType::None)
        return;
    Vector2i mouse_position = Mouse::getPosition(*game_window);
    Vector2i tile_position = mouseToTile(mouse_position);
    CircleShape rangeCircle;
    rangeCircle.setRadius(tile_size * 2);
    rangeCircle.setOrigin(rangeCircle.getRadius(), rangeCircle.getRadius());
    rangeCircle.setPosition(static_cast<float>(tile_position.x * tile_size + tile_size / 2),
                            static_cast<float>((tile_position.y + HEADER_HEIGHT) * tile_size + tile_size / 2));
    if (isBuildable(tile_position.x, tile_position.y))
    {
        rangeCircle.setFillColor(Color(0, 255, 0, 100));
    }
    else
    {
        rangeCircle.setFillColor(Color(255, 0, 0, 100));
    }
    game_window->draw(rangeCircle);
}

void gameBoard::handleMouseClick()
{
    Vector2i mouse_position = Mouse::getPosition(*game_window);
    if (normal_tower_buy_sprite.getGlobalBounds().contains(static_cast<float>(mouse_position.x), static_cast<float>(mouse_position.y)))
    {
        selectTower(TowerType::Normal);
    }
    else if (bomb_tower_buy_sprite.getGlobalBounds().contains(static_cast<float>(mouse_position.x), static_cast<float>(mouse_position.y)))
    {
        selectTower(TowerType::Bomb);
    }
    else if (ice_tower_buy_sprite.getGlobalBounds().contains(static_cast<float>(mouse_position.x), static_cast<float>(mouse_position.y)))
    {
        selectTower(TowerType::Ice);
    }
    else
    {
        if (selected_tower_type != TowerType::None)
        {
            placeTowerAt(mouse_position);
            selected_tower_type = TowerType::None;
        }
    }
}

Vector2i gameBoard::mouseToTile(Vector2i mouse_pos)
{
    int x = mouse_pos.x / tile_size;
    int y = (mouse_pos.y / tile_size) - HEADER_HEIGHT;
    return Vector2i(x, y);
}

void gameBoard::placeTowerAt(Vector2i mouse_pos)
{
    Vector2i cell = mouseToTile(mouse_pos);
    int x = cell.x;
    int y = cell.y;
    if (selected_tower_type == TowerType::Normal)
    {
        auto normal_tower = make_shared<normalTower>(x, y, shared_from_this());
        towers.push_back(normal_tower);
    }
    else if (selected_tower_type == TowerType::Bomb)
    {
        auto bomb_tower = make_shared<bombTower>(x, y, shared_from_this());
        towers.push_back(bomb_tower);
    }
    else if (selected_tower_type == TowerType::Ice)
    {
        auto ice_tower = make_shared<iceTower>(x, y, shared_from_this());
        towers.push_back(ice_tower);
    }
}

void gameBoard::createWindow()
{
    createMapTexture();
    calculateTileSize();
    game_window = new RenderWindow(VideoMode(tile_size * (grid_width + RIGHT_SIDE_PANEL_WIDTH), tile_size * (grid_height + HEADER_HEIGHT)), "gameBoard");
    return;
}

void gameBoard::calculateTileSize()
{
    int tile_size_to_fit_height = SCREEN_HEIGHT / (grid_height + HEADER_HEIGHT), tile_size_to_fit_width = SCREEN_WIDTH / (grid_width + RIGHT_SIDE_PANEL_WIDTH);
    tile_size_to_fit_height >= tile_size_to_fit_width ? tile_size = tile_size_to_fit_width : tile_size = tile_size_to_fit_height;
}

void gameBoard::createMapTexture()
{
    if (!deploy_area_texture.loadFromFile(DEPLOYABLE_AREA_TILE_ADDRESS))
        cerr << "Error: Failed to load deployable area texture!" << endl;
    if (!move_area_texture.loadFromFile(MOVEABLE_AREA_TILE_ADDRESS))
        cerr << "Error: Failed to load moveable area texture!" << endl;
    if (!header_texture.loadFromFile(HEADER_PICTURE_ADDRESS))
        cerr << "Error: Failed to lead header texture" << endl;
    if (!right_panel_texture.loadFromFile(RIGHTPANEL_PICTURE_ADDRESS))
        cerr << "Error: Failed to lead header texture" << endl;
    map_texture[DEPLOYABLE_AREA] = &deploy_area_texture;
    map_texture[MOVABLE_AREA] = &move_area_texture;
    map_texture[START_POINT] = &move_area_texture;
    map_texture[FINISH_POINT] = &move_area_texture;
    map_texture[HEADER] = &header_texture;
    map_texture[RIGHT_PANEL] = &right_panel_texture;
}

void gameBoard::drawWindow()
{
    for (auto &tile : header_tiles)
        game_window->draw(tile);
    for (auto &tile : right_side_tiles)
        game_window->draw(tile);
    for (int y = 0; y < grid_height; ++y)
    {
        for (int x = 0; x < grid_width; ++x)
        {
            int tileId = grid[y][x];
            Texture *texture = map_texture[tileId];
            Sprite tile_sprite(*texture);
            tile_sprite.setTextureRect(IntRect(0, 0, texture->getSize().x, texture->getSize().y));
            tile_sprite.setScale(static_cast<float>(tile_size) / texture->getSize().x, static_cast<float>(tile_size) / texture->getSize().y);
            tile_sprite.setPosition(x * tile_size, (y + HEADER_HEIGHT) * tile_size);
            game_window->draw(tile_sprite);
        }
    }
    game_window->draw(ice_tower_buy_sprite);
    game_window->draw(normal_tower_buy_sprite);
    game_window->draw(bomb_tower_buy_sprite);
    animated_coin.draw(*game_window);
}

Vector2i gameBoard::getStartPoint()
{
    for (int y = 0; y < grid_height; y++)
        for (int x = 0; x < grid_width; x++)
        {
            if (grid[y][x] == START_POINT)
                return Vector2i(x, y);
        }
    return {0, 0};
}

Vector2i gameBoard::getFinishPoint()
{
    for (int y = 0; y < grid_height; y++)
        for (int x = 0; x < grid_width; x++)
        {
            if (grid[y][x] == FINISH_POINT)
                return Vector2i(x, y);
        }
    return {0, 0};
}

void gameBoard::decreseHealth(int damage)
{
    health -= damage;
}

void gameBoard::findThePath(Vector2i current, Vector2i finish, vector<Vector2i> &path)
{
    if (current == finish)
        return;
    else
    {
        int x = current.x, y = current.y;
        vector<Vector2i> directions = {
            {0, 1},  // Down
            {0, -1}, // Up
            {1, 0},  // Right
            {-1, 0}  // Left
        };

        if (grid[y][x] == START_POINT)
        {
            path.clear();
            if (grid[y + 1][x] == MOVABLE_AREA)
            {
                path.push_back(Vector2i(x, y + 1));
                findThePath(Vector2i(x, y + 1), finish, path);
            }
            else if (grid[y][x + 1] == MOVABLE_AREA)
            {
                path.push_back(Vector2i(x + 1, y));
                findThePath(Vector2i(x + 1, y), finish, path);
            }
            else if (grid[y][x - 1] == MOVABLE_AREA)
            {
                path.push_back(Vector2i(x - 1, y));
                findThePath(Vector2i(x - 1, y), finish, path);
            }
            else if (grid[y - 1][x] == MOVABLE_AREA)
            {
                path.push_back(Vector2i(x, y - 1));
                findThePath(Vector2i(x, y - 1), finish, path);
            }
        }
        else
        {
            int validNeighborCount = 0;
            for (auto dir : directions)
            {
                int newX_check = x + dir.x;
                int newY_check = y + dir.y;
                if (newY_check >= 0 && newY_check < grid_height && newX_check >= 0 && newX_check < grid_width &&
                    (grid[newY_check][newX_check] == MOVABLE_AREA || grid[newY_check][newX_check] == FINISH_POINT))
                {
                    validNeighborCount++;
                }
            }

            if (validNeighborCount >= 3)
            {
                if ((grid[y + 1][x] == MOVABLE_AREA || grid[y + 1][x] == FINISH_POINT) &&
                    (path.size() >= 2 && path[path.size() - 2] == Vector2i(x, y - 1))) // Corrected: came from (x, y-1)
                {
                    path.push_back(Vector2i(x, y + 1));
                    findThePath(Vector2i(x, y + 1), finish, path);
                    if (path.back() == finish)
                        return; // Optimization: if path found, propagate return
                }
                // Try Right (if came from Left)
                else if ((grid[y][x + 1] == MOVABLE_AREA || grid[y][x + 1] == FINISH_POINT) &&
                         (path.size() >= 2 && path[path.size() - 2] == Vector2i(x - 1, y))) // Corrected
                {
                    path.push_back(Vector2i(x + 1, y));
                    findThePath(Vector2i(x + 1, y), finish, path);
                    if (path.back() == finish)
                        return;
                }
                // Try Left (if came from Right)
                else if ((grid[y][x - 1] == MOVABLE_AREA || grid[y][x - 1] == FINISH_POINT) &&
                         (path.size() >= 2 && path[path.size() - 2] == Vector2i(x + 1, y))) // Corrected
                {
                    path.push_back(Vector2i(x - 1, y));
                    findThePath(Vector2i(x - 1, y), finish, path);
                    if (path.back() == finish)
                        return;
                }
                // Try Up (if came from Down)
                else if ((grid[y - 1][x] == MOVABLE_AREA || grid[y - 1][x] == FINISH_POINT) &&
                         (path.size() >= 2 && path[path.size() - 2] == Vector2i(x, y + 1))) // Corrected
                {
                    path.push_back(Vector2i(x, y - 1));
                    findThePath(Vector2i(x, y - 1), finish, path);
                    if (path.back() == finish)
                        return;
                }
                // Fallback: if no "straight" moves, try any valid non-backward move (optional, or could be part of the else below)
                // This part might need more thought if the above strict junction logic leads to dead ends.
                // For now, if none of the junction conditions met, it will fall through or do nothing here.
            }
            else // Non-Junction or Junction fallback
            {
                Vector2i next_cell_down(x, y + 1);
                Vector2i next_cell_right(x + 1, y);
                Vector2i next_cell_left(x - 1, y);
                Vector2i next_cell_up(x, y - 1);

                bool can_move_down = (grid[y + 1][x] == MOVABLE_AREA || grid[y + 1][x] == FINISH_POINT);
                bool can_move_right = (grid[y][x + 1] == MOVABLE_AREA || grid[y][x + 1] == FINISH_POINT);
                bool can_move_left = (grid[y][x - 1] == MOVABLE_AREA || grid[y][x - 1] == FINISH_POINT);
                bool can_move_up = (grid[y - 1][x] == MOVABLE_AREA || grid[y - 1][x] == FINISH_POINT);

                // Try Down
                if (can_move_down && (path.size() < 2 || next_cell_down != path[path.size() - 2]))
                {
                    path.push_back(next_cell_down);
                    findThePath(next_cell_down, finish, path);
                    if (!path.empty() && path.back() == finish)
                        return; // if path found
                    // If your function is void and you don't pop_back, the failed path remains.
                    // If you want to try other directions from *this* node if this fails,
                    // you'd need pop_back() here and not use else-if.
                }
                // Try Right
                else if (can_move_right && (path.size() < 2 || next_cell_right != path[path.size() - 2]))
                {
                    path.push_back(next_cell_right);
                    findThePath(next_cell_right, finish, path);
                    if (!path.empty() && path.back() == finish)
                        return;
                }
                // Try Left
                else if (can_move_left && (path.size() < 2 || next_cell_left != path[path.size() - 2]))
                {
                    path.push_back(next_cell_left);
                    findThePath(next_cell_left, finish, path);
                    if (!path.empty() && path.back() == finish)
                        return;
                }
                // Try Up
                else if (can_move_up && (path.size() < 2 || next_cell_up != path[path.size() - 2]))
                {
                    path.push_back(next_cell_up);
                    findThePath(next_cell_up, finish, path);
                    if (!path.empty() && path.back() == finish)
                        return;
                }
            }
        }
    }
    return;
}

vector<vector<int>> gameBoard::readGridFromFile(string FileAdress)
{
    ifstream File(FileAdress);
    vector<vector<int>> grid;
    string line;
    while (getline(File, line))
    {
        vector<int> row;
        int tileId;
        for (char c : line)
        {
            switch (c)
            {
            case '-':
                tileId = DEPLOYABLE_AREA;
                break;
            case 'O':
                tileId = MOVABLE_AREA;
                break;
            case 'S':
                tileId = START_POINT;
                break;
            case 'F':
                tileId = FINISH_POINT;
                break;
            default:
                break;
            }
            row.push_back(tileId);
        }
        grid.push_back(row);
    }
    File.close();
    return grid;
}