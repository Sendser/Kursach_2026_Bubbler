#include "Player.h"
#include <cstdlib>

Player::Player(int startRow, int startCol) {
    row = startRow;
    col = startCol;
}

void Player::move(int rowOffset, int colOffset, GameMap& gameMap) {
    if (std::abs(rowOffset) + std::abs(colOffset) != 1) {
        return;
    }

    int newRow = row + rowOffset;
    int newCol = col + colOffset;
    TileType destination = gameMap.getTile(newRow, newCol);

    if (destination == TileType::Wall) {
        return;
    }

    if (destination == TileType::Barrel) {
        if (rowOffset != 0) {
            return;
        }

        int barrelTargetRow = newRow;
        int barrelTargetCol = newCol + colOffset;

        if (gameMap.getTile(barrelTargetRow, barrelTargetCol) != TileType::Empty) {
            return;
        }

        gameMap.setTile(barrelTargetRow, barrelTargetCol, TileType::Barrel);
        gameMap.setTile(newRow, newCol, TileType::Empty);
        row = newRow;
        col = newCol;
        return;
    }

    if (destination == TileType::Dirt) {
        gameMap.setTile(newRow, newCol, TileType::Empty);
    }

    if (destination == TileType::Strawberry) {
        gameMap.setTile(newRow, newCol, TileType::Empty);
        ++collectedStrawberries;
    }

    row = newRow;
    col = newCol;
}

int Player::getCollectedStrawberries() {
    return collectedStrawberries;
}

int Player::getRow() {
    return row;
}

int Player::getCol() {
    return col;
}

bool Player::isCrash(int targetRow, int targetCol) {
    return row == targetRow && col == targetCol;
}

void Player::draw(sf::RenderWindow& window, sf::Vector2f mapPosition) {
    float centerX = mapPosition.x + col * GameMap::CELL_SIZE + GameMap::CELL_SIZE / 2.0f;
    float centerY = mapPosition.y + row * GameMap::CELL_SIZE + GameMap::CELL_SIZE / 2.0f;

    sf::CircleShape head(7.0f);
    head.setFillColor(sf::Color::Red);
    head.setOrigin(7.0f, 7.0f);
    head.setPosition(centerX, centerY - 6.0f);

    sf::RectangleShape body(sf::Vector2f(4.0f, 13.0f));
    body.setFillColor(sf::Color::Red);
    body.setOrigin(2.0f, 0.0f);
    body.setPosition(centerX, centerY + 1.0f);

    sf::RectangleShape leftLeg(sf::Vector2f(4.0f, 10.0f));
    leftLeg.setFillColor(sf::Color::Red);
    leftLeg.setOrigin(2.0f, 0.0f);
    leftLeg.setPosition(centerX - 3.0f, centerY + 12.0f);
    leftLeg.setRotation(15.0f);

    sf::RectangleShape rightLeg(sf::Vector2f(4.0f, 10.0f));
    rightLeg.setFillColor(sf::Color::Red);
    rightLeg.setOrigin(2.0f, 0.0f);
    rightLeg.setPosition(centerX + 3.0f, centerY + 12.0f);
    rightLeg.setRotation(-15.0f);
    window.draw(head);
    window.draw(body);
    window.draw(leftLeg);
    window.draw(rightLeg);
}
