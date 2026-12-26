#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <utility>

enum class TileType {
    Wall,
    Dirt,
    Empty,
    Barrel,
    Strawberry
};

class GameMap {
public:
    static constexpr int WIDTH = 16;
    static constexpr int HEIGHT = 10;
    static constexpr int CELL_SIZE = 32;

    bool loadFromFile(std::string& filename);
    TileType getTile(int row, int col);
    void setTile(int row, int col, TileType newType);
    bool isWall(int row, int col);
    bool isWalk(int row, int col);
    int getInitialStrawberryCount();
    int getRemainStrawberryCount();
    std::vector<std::pair<int, int>>& getEnemySpawns();
    void draw(sf::RenderWindow& window, sf::Vector2f position);

private:
    static TileType charToTile(char symbol);
    TileType tiles[HEIGHT][WIDTH];
    int initialStrawberryCount = 0;
    int remainStrawberryCount = 0;
    std::vector<std::pair<int, int>> enemySpawns;
};
