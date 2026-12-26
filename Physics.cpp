#include "Physics.h"

bool Physics::update(GameMap& gameMap, Player& player) {
    for (int row = GameMap::HEIGHT - 2; row >= 1; --row) {
        for (int col = 1; col < GameMap::WIDTH - 1; ++col) {
            if (gameMap.getTile(row, col) != TileType::Barrel) {
                continue;
            }

            int belowRow = row + 1;
            int belowCol = col;
            TileType below = gameMap.getTile(belowRow, belowCol);

            if (player.isCrash(belowRow, belowCol)) {
                return true;
            }

            if (below == TileType::Empty) {
                gameMap.setTile(row, col, TileType::Empty);
                gameMap.setTile(belowRow, belowCol, TileType::Barrel);
            }
            else if (below == TileType::Wall) {
                gameMap.setTile(belowRow, belowCol, TileType::Barrel);
                gameMap.setTile(row, col, TileType::Empty);
            }
        }
    }
    return false;
}
