#pragma once

#include <cstddef>
#include <string>
#include <vector>
#include "GameMap.h"

class LevelManager {
public:
    LevelManager();
    bool loadCurrent(GameMap& gameMap);
    bool loadNext(GameMap& gameMap);
    void restartCurrent(GameMap& gameMap);
    int getCurrentLevel();
    int getTotalLevels();
    bool hasNextLevel();

private:
    std::vector<std::string> levelFiles;
    std::size_t currentIndex = 0;
};
