#pragma once

#include "GameMap.h"
#include "Player.h"

class Physics {
public:
    bool update(GameMap& gameMap, Player& player);
};
