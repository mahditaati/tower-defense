#include "gameBoard.h"
#include <SFML/Graphics.hpp>

using namespace std;
using namespace sf;

gameBoard::gameBoard()
{
    grid_width = 0, grid_height = 0, tile_size = 0;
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
    int textureHeight = header_texture.getSize().y;
    // int startX = (textureWidth / 2) - ((grid_width + RIGHT_SIDE_PANEL_WIDTH) * tile_size / 2);
    // int startY = (textureHeight / 2) - (HEADER_HEIGHT * tile_size / 2);
    Sprite tile_sprite;
    tile_sprite.setTexture(header_texture);
    tile_sprite.setScale(static_cast<float>(tile_size) * (grid_width + RIGHT_SIDE_PANEL_WIDTH) / textureWidth, static_cast<float>(tile_size) * ( HEADER_HEIGHT) / textureHeight);
    tile_sprite.setPosition(0,0);
    header_tiles.push_back(tile_sprite);
    // for (unsigned int y = 0; y < HEADER_HEIGHT; ++y)
    // {
    //     for (unsigned int x = 0; x < static_cast<unsigned int>(grid_width + RIGHT_SIDE_PANEL_WIDTH); ++x)
    //     {
    //         Sprite tile_sprite;
    //         tile_sprite.setTexture(header_texture);
    //         IntRect texture_rect(startX + x * tile_size, startY + y * tile_size, tile_size, tile_size);
    //         tile_sprite.setTextureRect(texture_rect);
    //         tile_sprite.setPosition(static_cast<float>(x * tile_size), static_cast<float>(y * tile_size));
    //         header_tiles.push_back(tile_sprite);
    //     }
    // }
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

int gameBoard::getTileSize(){
    return tile_size;
}

void gameBoard::initializeBoard()
{
    grid = readGridFromFile(GRID_FILE_ADDRESS);
    grid_height = grid.size();
    grid_width = grid[0].size();
    createWindow();
    createHeader();
    setRightSideSprite();
    drawWindow();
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
            tile_sprite.setScale(static_cast<float>(tile_size) / texture->getSize().x, static_cast<float>(tile_size) / texture->getSize().y); // edited from the file in github might not work as expected
            tile_sprite.setPosition(x * tile_size, (y + HEADER_HEIGHT) * tile_size);
            game_window->draw(tile_sprite);
        }
    }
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

vector<Vector2i> gameBoard::findThePath(Vector2i current, Vector2i finish, vector<Vector2i> &path)
{
    if (current == finish)
        return path;
    else
    {
        int x = current.x, y = current.y;
        if (grid[y][x] != START_POINT)
        {
            if (grid[y + 1][x] == MOVABLE_AREA && path[path.size() - 1] == Vector2i(y - 1, x))
            {
                path.push_back(Vector2i(y + 1, x));
                findThePath(Vector2i(y + 1, x), finish, path);
            }
            else if (grid[y][x + 1] == MOVABLE_AREA && path[path.size() - 1] == Vector2i(y, x - 1))
            {
                path.push_back(Vector2i(y, x + 1));
                findThePath(Vector2i(y, x + 1), finish, path);
            }
            else if (grid[y][x - 1] == MOVABLE_AREA && path[path.size() - 1] == Vector2i(y, x + 1))
            {
                path.push_back(Vector2i(y, x - 1));
                findThePath(Vector2i(y, x - 1), finish, path);
            }
            else if (grid[y - 1][x] == MOVABLE_AREA && path[path.size() - 1] == Vector2i(y + 1, x))
            {
                path.push_back(Vector2i(y - 1, x));
                findThePath(Vector2i(y - 1, x), finish, path);
            }
        }
        else
        {
            if (grid[y + 1][x] == MOVABLE_AREA)
            {
                path.push_back(Vector2i(y + 1, x));
                findThePath(Vector2i(y + 1, x), finish, path);
            }
            else if (grid[y][x + 1] == MOVABLE_AREA)
            {
                path.push_back(Vector2i(y, x + 1));
                findThePath(Vector2i(y, x + 1), finish, path);
            }
            else if (grid[y][x - 1] == MOVABLE_AREA)
            {
                path.push_back(Vector2i(y, x - 1));
                findThePath(Vector2i(y, x - 1), finish, path);
            }
            else if (grid[y - 1][x] == MOVABLE_AREA)
            {
                path.push_back(Vector2i(y - 1, x));
                findThePath(Vector2i(y - 1, x), finish, path);
            }
        }
    }
    return path;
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