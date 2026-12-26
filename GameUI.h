#pragma once

#include <SFML/Graphics.hpp>
#include <string>

class GameUI {
public:
    bool loadFont(const std::string& filename);
    void draw(sf::RenderWindow& window, int score, int level, int collectedBerries, int totalBerries);

private:
    sf::Font font;
};
