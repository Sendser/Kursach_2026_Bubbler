#include "GameUI.h"
#include <string>

bool GameUI::loadFont(const std::string& filename) {
    return font.loadFromFile(filename);
}

void GameUI::draw(sf::RenderWindow& window, int score, int level, int collectedBerries, int totalBerries) {
    float right = static_cast<float>(window.getSize().x) - 24.0f;
    sf::String labels[] = {"SCORE: " + std::to_string(score), "LEVEL: " + std::to_string(level), 
        "BERRIES: " + std::to_string(collectedBerries) + "/" + std::to_string(totalBerries)};

    for (std::size_t i = 0; i < 3; ++i) {
        sf::Text text;
        text.setFont(font);
        text.setString(labels[i]);
        text.setCharacterSize(20);
        text.setFillColor(sf::Color(245, 230, 170));
        text.setStyle(sf::Text::Bold);
        text.setPosition(0.0f, 18.0f + i * 30.0f);
        sf::FloatRect bounds = text.getLocalBounds();
        text.setPosition(right - bounds.width - bounds.left, 18.0f + i * 30.0f);
        window.draw(text);
    }
}
