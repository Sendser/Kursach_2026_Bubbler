#pragma once

#include <SFML/Graphics.hpp>
#include "GameMap.h"

class Player {
public:
    Player(int startRow, int startCol);
    void move(int rowOffset, int colOffset, GameMap& gameMap);
    void draw(sf::RenderWindow& window, sf::Vector2f mapPosition);
    int getCollectedStrawberries();
    int getRow();
    int getCol();
    bool isCrash(int targetRow, int targetCol);

private:
    int row;
    int col;
    int collectedStrawberries = 0;
};
