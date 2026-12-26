#pragma once

#include <SFML/Graphics.hpp>
#include "GameMap.h"

class Enemy {
public:
    Enemy(int startRow, int startCol);
    bool update(GameMap& gameMap, int playerRow, int playerCol);
    void draw(sf::RenderWindow& window, sf::Vector2f mapPosition);
    int getRow();
    int getCol();
    bool isAlive();
    void kill();

private:
    int row;
    int col;
    int rowDirection = 0;
    int colDirection = 1;
    bool alive = true;
    bool canMoveTo(GameMap& gameMap, int targetRow, int targetCol);
};
