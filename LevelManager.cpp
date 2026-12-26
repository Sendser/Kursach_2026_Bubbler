#include "LevelManager.h"
#include "GameMap.h"

LevelManager::LevelManager() {
    levelFiles.push_back("levels/level1.txt");
    levelFiles.push_back("levels/level2.txt");
}

bool LevelManager::loadCurrent(GameMap& gameMap) {
    if (currentIndex >= levelFiles.size()) {
        return false;
    }
    return gameMap.loadFromFile(levelFiles[currentIndex]);
}

bool LevelManager::loadNext(GameMap& gameMap) {
    if (!hasNextLevel()) {
        return false;
    }

    ++currentIndex;
    return loadCurrent(gameMap);
}

void LevelManager::restartCurrent(GameMap& gameMap) {
    loadCurrent(gameMap);
}

int LevelManager::getCurrentLevel() {
    return static_cast<int>(currentIndex) + 1;
}

int LevelManager::getTotalLevels() {
    return static_cast<int>(levelFiles.size());
}

bool LevelManager::hasNextLevel() {
    return currentIndex + 1 < levelFiles.size();
}
