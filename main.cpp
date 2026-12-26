#include <windows.h>
#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>
#include <vector>
#include <utility>
#include "GameMap.h"
#include "Player.h"
#include "Physics.h"
#include "Enemy.h"
#include "GameUI.h"
#include "LevelManager.h"

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    
    sf::RenderWindow window(sf::VideoMode(800, 600), "Bubbler");
    window.setFramerateLimit(60);
    GameMap gameMap;
    LevelManager levelManager;

    if (!levelManager.loadCurrent(gameMap)) {
        std::cerr << "Не удалось загрузить первый уровень" << std::endl;
        return 1;
    }

    float mapWidth = GameMap::WIDTH * GameMap::CELL_SIZE;
    float mapHeight = GameMap::HEIGHT * GameMap::CELL_SIZE;
    sf::Vector2f mapPosition((800.0f - mapWidth) / 2.0f, (600.0f - mapHeight) / 2.0f);

    GameUI gameUI;
    if (!gameUI.loadFont("C:/Windows/Fonts/arial.ttf")) {
        std::cerr << "Не удалось загрузить шрифт Arial" << std::endl;
        return 1;
    }

    Player player(2, 2);
    Physics physics;
    std::vector<Enemy> enemies;

    auto createEnemies = [&]() {
        enemies.clear();
        for (auto& spawn : gameMap.getEnemySpawns())
            enemies.emplace_back(spawn.first, spawn.second);
    };

    auto restartLevel = [&]() {
        levelManager.restartCurrent(gameMap);
        player = Player(2, 2);
        createEnemies();
    };

    createEnemies();
    int score = 0;
    bool gameOver = false;
    bool gameWon = false;

    sf::Clock enemyClock;
    sf::Clock physicsClock;
    sf::Time enemyInterval = sf::seconds(0.4f);
    sf::Time physicsInterval = sf::seconds(0.35f);

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();

            if (event.type == sf::Event::KeyPressed) {
                if (gameOver && event.key.code == sf::Keyboard::R) {
                    restartLevel();
                    gameOver = false;
                    enemyClock.restart();
                    physicsClock.restart();
                    continue;
                }

                if (gameWon && event.key.code == sf::Keyboard::R) {
                    levelManager = LevelManager();
                    levelManager.loadCurrent(gameMap);
                    score = 0;
                    player = Player(2, 2);
                    createEnemies();
                    gameWon = false;
                    enemyClock.restart();
                    physicsClock.restart();
                    continue;
                }

                if (!gameOver && !gameWon) {
                    int rowOffset = 0;
                    int colOffset = 0;

                    switch (event.key.code) {
                        case sf::Keyboard::Up:
                        rowOffset = -1;
                        break;
                        
                        case sf::Keyboard::Down:
                        rowOffset = 1;
                        break;
                        
                        case sf::Keyboard::Left:
                        colOffset = -1;
                        break;
                        
                        case sf::Keyboard::Right:
                        colOffset = 1;
                        break;

                        default: break;
                    }

                    if (rowOffset != 0 || colOffset != 0) {
                        const int before = player.getCollectedStrawberries();
                        player.move(rowOffset, colOffset, gameMap);
                        score += (player.getCollectedStrawberries() - before) * 100;
                    }
                }
            }
        }

        if (!gameOver && !gameWon && enemyClock.getElapsedTime() >= enemyInterval) {
            enemyClock.restart();

            std::vector<std::pair<int, int>> oldPositions;
            for (Enemy& enemy : enemies) {
                oldPositions.emplace_back(enemy.getRow(), enemy.getCol());
            }

            for (Enemy& enemy : enemies) {
                if (enemy.isAlive() && enemy.update(gameMap, player.getRow(), player.getCol())) {
                    gameOver = true;
                }
            }

            for (std::size_t i = 0; i < enemies.size(); ++i) {
                if (!enemies[i].isAlive()) {
                    continue;
                }

                for (std::size_t j = i + 1; j < enemies.size(); ++j) {
                    if (!enemies[j].isAlive()) {
                        continue;
                    }
                    bool sameCell = enemies[i].getRow() == enemies[j].getRow() && enemies[i].getCol() == enemies[j].getCol();
                    bool crossed = enemies[i].getRow() == oldPositions[j].first && enemies[i].getCol() == oldPositions[j].second &&
                        enemies[j].getRow() == oldPositions[i].first && enemies[j].getCol() == oldPositions[i].second;

                    if (sameCell || crossed) {
                        enemies[i].kill();
                        enemies[j].kill();
                        score += 400;
                        break;
                    }
                }
            }
        }

        if (!gameOver && !gameWon) {
            for (Enemy& enemy : enemies) {
                if (enemy.isAlive() && enemy.getRow() == player.getRow() && enemy.getCol() == player.getCol()) {
                    gameOver = true;
                }  
            }
        }

        if (!gameOver && !gameWon && physicsClock.getElapsedTime() >= physicsInterval) {
            physicsClock.restart();
            gameOver = physics.update(gameMap, player);
        }

        if (!gameOver && !gameWon && gameMap.getRemainStrawberryCount() == 0) {
            score += 500;

            if (levelManager.loadNext(gameMap)) {
                player = Player(2, 2);
                createEnemies();
                enemyClock.restart();
                physicsClock.restart();
            }
            else {
                gameWon = true;
            }
        }

        std::string title = "Bubbler | SCORE: " + std::to_string(score) + " | LEVEL: " + std::to_string(levelManager.getCurrentLevel());

        if (gameOver) {
            title += " | GAME OVER - press R to restart level";
        }    
        else if (gameWon) {
            title += " | ALL LEVELS COMPLETE - press R for new game";
        }
        window.setTitle(title);
        window.clear(sf::Color(15, 15, 20));
        gameMap.draw(window, mapPosition);
        player.draw(window, mapPosition);

        for (Enemy& enemy : enemies) {
            enemy.draw(window, mapPosition);
        }

        gameUI.draw(window, score, levelManager.getCurrentLevel(), player.getCollectedStrawberries(), gameMap.getInitialStrawberryCount());
        window.display();
    }
}
