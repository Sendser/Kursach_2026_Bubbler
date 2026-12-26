#include "Enemy.h"
#include <array>
#include <algorithm>

Enemy::Enemy(int startRow, int startCol) {
    row = startRow;
    col = startCol;
}

bool Enemy::canMoveTo(GameMap& gameMap, int targetRow, int targetCol) {
    return gameMap.getTile(targetRow, targetCol) == TileType::Empty;
}

bool Enemy::update(GameMap& gameMap, int playerRow, int playerCol) {
    if (!alive) {
        return false;
    }

    int nextRow = row + rowDirection;
    int nextCol = col + colDirection;

    if (nextRow == playerRow && nextCol == playerCol) {
        return true;
    }

    if (canMoveTo(gameMap, nextRow, nextCol)) {
        row = nextRow;
        col = nextCol;
        return false;
    }


    std::array<std::pair<int,int>, 3> alternatives = {{{-colDirection, rowDirection}, {colDirection, -rowDirection},
    {-rowDirection, -colDirection}}};

    for (std::pair<int, int>& direction : alternatives) {
        nextRow = row + direction.first;
        nextCol = col + direction.second;
        if (nextRow == playerRow && nextCol == playerCol){
            return true;
        }

        if (canMoveTo(gameMap, nextRow, nextCol)) {
            rowDirection = direction.first;
            colDirection = direction.second;
            row = nextRow;
            col = nextCol;
            break;
        }
    }
    return false;
}

void Enemy::draw(sf::RenderWindow& window, sf::Vector2f mapPosition) {
    if (!alive) {
        return;
    }
    
    float cx = mapPosition.x + col * GameMap::CELL_SIZE + GameMap::CELL_SIZE / 2.0f;
    float cy = mapPosition.y + row * GameMap::CELL_SIZE + GameMap::CELL_SIZE / 2.0f;
    sf::CircleShape head(8.0f);
    head.setOrigin(8.0f, 8.0f);
    head.setPosition(cx, cy - 5.0f);
    head.setFillColor(sf::Color(45, 100, 230));
    sf::RectangleShape body({5.0f, 13.0f});
    body.setOrigin(2.5f, 0.0f);
    body.setPosition(cx, cy + 2.0f);
    body.setFillColor(sf::Color(35, 75, 190));
    sf::RectangleShape leftLeg({4.0f, 8.0f});
    leftLeg.setPosition(cx - 5.0f, cy + 13.0f);
    leftLeg.setFillColor(sf::Color(35, 75, 190));
    sf::RectangleShape rightLeg({4.0f, 8.0f});
    rightLeg.setPosition(cx + 1.0f, cy + 13.0f);
    rightLeg.setFillColor(sf::Color(35, 75, 190));
    window.draw(head);
    window.draw(body);
    window.draw(leftLeg);
    window.draw(rightLeg);
}

int Enemy::getRow() {
    return row; 
}
int Enemy::getCol() { 
    return col; 
}
bool Enemy::isAlive() { 
    return alive; 
}
void Enemy::kill() { 
    alive = false; 
}
