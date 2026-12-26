#include "GameMap.h"
#include <fstream>
#include <iostream>
#include <utility>

TileType GameMap::charToTile(char symbol) {
    switch (symbol) {
        case '#': 
        return TileType::Wall;

        case 'D': 
        return TileType::Dirt;

        case '_': 
        return TileType::Empty;

        case 'B':
        return TileType::Barrel;

        case '*': 
        return TileType::Strawberry;

        case 'E': 
        return TileType::Empty;

        default:  
        return TileType::Empty;
    }
}

bool GameMap::loadFromFile(std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Не удалось открыть карту: " << filename << std::endl;
        return false;
    }

    int strawberryCount = 0;
    std::vector<std::pair<int, int>> loadedEnemySpawns;
    std::string line;
    int row = 0;

    while (std::getline(file, line)) {
        if (row >= HEIGHT) {
            std::cerr << "Неверная высота карты" << std::endl;
            return false;
        }

        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }

        if (line.size() != WIDTH) {
            std::cerr << "Неверная ширина строки" << std::endl;
            return false;
        }

        int col = 0;

        for (char symbol : line) {
            if (symbol != '#' && symbol != 'D' && symbol != '_' && symbol != 'B' && symbol != '*' && symbol != 'E') {
                std::cerr << "Неизвестный символ " << symbol << std::endl;
                return false;
            }

            if (symbol == 'E') {
                loadedEnemySpawns.emplace_back(row, col);
            }

            TileType tile = charToTile(symbol);

            if (tile == TileType::Strawberry) {
                ++strawberryCount;
            }

            tiles[row][col] = tile;
            ++col;
        }
        ++row;
    }

    if (row != HEIGHT) {
        std::cerr << "Неверная высота карты" << std::endl;
        return false;
    }

    initialStrawberryCount = strawberryCount;
    remainStrawberryCount = strawberryCount;
    enemySpawns = loadedEnemySpawns;

    std::cout << "Карта загружена" << std::endl;
    return true;
}

void GameMap::setTile(int row, int col, TileType newType) {
    if (row < 0 || row >= HEIGHT || col < 0 || col >= WIDTH) {
        return;
    }

    TileType oldType = tiles[row][col];
    if (oldType == TileType::Strawberry && newType != TileType::Strawberry) {
        --remainStrawberryCount;
    }
    else if (oldType != TileType::Strawberry && newType == TileType::Strawberry) {
        ++remainStrawberryCount;
    }
    tiles[row][col] = newType;
}

TileType GameMap::getTile(int row, int col) {
    if (row < 0 || row >= HEIGHT || col < 0 || col >= WIDTH) {
        return TileType::Wall;
    }

    return tiles[row][col];
}

bool GameMap::isWall(int row, int col) {
    return getTile(row, col) == TileType::Wall;
}

bool GameMap::isWalk(int row, int col) {
    TileType tile = getTile(row, col);
    return tile == TileType::Empty || tile == TileType::Dirt || tile == TileType::Strawberry;
}

int GameMap::getInitialStrawberryCount() {
    return initialStrawberryCount;
}

int GameMap::getRemainStrawberryCount() {
    return remainStrawberryCount;
}

std::vector<std::pair<int, int>>& GameMap::getEnemySpawns() {
    return enemySpawns;
}

void GameMap::draw(sf::RenderWindow& window, sf::Vector2f position) {
    for (int row = 0; row < HEIGHT; ++row) {
        for (int col = 0; col < WIDTH; ++col) {
            float x = position.x + col * CELL_SIZE;
            float y = position.y + row * CELL_SIZE;
            TileType tile = tiles[row][col];
            sf::RectangleShape cell(sf::Vector2f(CELL_SIZE, CELL_SIZE));
            cell.setPosition(x, y);
            cell.setOutlineThickness(-1.0f);
            cell.setOutlineColor(sf::Color(15, 15, 20));

            switch (tile) {
                case TileType::Wall:
                    cell.setFillColor(sf::Color(90, 90, 100));
                    window.draw(cell);
                    break;

                case TileType::Dirt:
                    cell.setFillColor(sf::Color(80, 150, 70));
                    window.draw(cell);
                    break;

                case TileType::Empty:
                    cell.setFillColor(sf::Color(25, 25, 35));
                    window.draw(cell);
                    break;

                case TileType::Barrel: {
                    cell.setFillColor(sf::Color(25, 25, 35));
                    window.draw(cell);

                    sf::RectangleShape barrel(sf::Vector2f(22.0f, 22.0f));
                    barrel.setPosition(x + 5.0f, y + 5.0f);
                    barrel.setFillColor(sf::Color(150, 90, 45));
                    window.draw(barrel);
                    break;
                }

                case TileType::Strawberry: {
                    cell.setFillColor(sf::Color(25, 25, 35));
                    window.draw(cell);

                    sf::CircleShape berry(8.0f);
                    berry.setOrigin(8.0f, 8.0f);
                    berry.setPosition(x + CELL_SIZE / 2.0f, y + CELL_SIZE / 2.0f + 3.0f);
                    berry.setFillColor(sf::Color(220, 45, 55));
                    window.draw(berry);

                    sf::CircleShape leaf(4.0f, 3);
                    leaf.setOrigin(4.0f, 4.0f);
                    leaf.setPosition(x + CELL_SIZE / 2.0f - 3.0f, y + CELL_SIZE / 2.0f - 5.0f);
                    leaf.setFillColor(sf::Color(70, 190, 75));
                    window.draw(leaf);
                    leaf.setPosition(x + CELL_SIZE / 2.0f + 3.0f, y + CELL_SIZE / 2.0f - 5.0f);
                    window.draw(leaf);
                    break;
                }
            }
        }
    }
}
