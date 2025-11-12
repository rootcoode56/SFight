#include "GameState.h"
#include <iostream>

GameState::GameState()
    : currentState(GameStateType::MENU), difficulty(Difficulty::MEDIUM) {
    // Try to load a font - will use default if not found
    if (!font.openFromFile("C:/Windows/Fonts/arial.ttf")) {
        std::cout << "Warning: Could not load font, using default rendering" << std::endl;
    }
}

float GameState::getDifficultyMultiplier() const {
    switch (difficulty) {
        case Difficulty::EASY:
            return Constants::EASY_MULTIPLIER;
        case Difficulty::MEDIUM:
            return Constants::MEDIUM_MULTIPLIER;
        case Difficulty::HARD:
            return Constants::HARD_MULTIPLIER;
        default:
            return 1.0f;
    }
}

void GameState::renderMenu(sf::RenderWindow& window) {
    drawText(window, "SHADOW FIGHT", 400.0f, 100.0f, 72, sf::Color::White);
    drawText(window, "Select Difficulty:", 450.0f, 250.0f, 36, sf::Color(200, 200, 200));
    
    sf::Color easyColor = (difficulty == Difficulty::EASY) ? 
                          sf::Color(100, 255, 100) : sf::Color(150, 150, 150);
    sf::Color mediumColor = (difficulty == Difficulty::MEDIUM) ? 
                            sf::Color(255, 255, 100) : sf::Color(150, 150, 150);
    sf::Color hardColor = (difficulty == Difficulty::HARD) ? 
                          sf::Color(255, 100, 100) : sf::Color(150, 150, 150);
    
    drawText(window, "1. EASY", 520.0f, 320.0f, 32, easyColor);
    drawText(window, "2. MEDIUM", 490.0f, 370.0f, 32, mediumColor);
    drawText(window, "3. HARD", 520.0f, 420.0f, 32, hardColor);
    
    drawText(window, "Press ENTER to Start", 450.0f, 520.0f, 28, sf::Color(180, 180, 255));
    
    drawText(window, "Controls:", 100.0f, 550.0f, 24, sf::Color(150, 150, 150));
    drawText(window, "A/D - Move  |  W - Jump  |  SPACE - Attack", 100.0f, 580.0f, 20, sf::Color(120, 120, 120));
    drawText(window, "S - Block  |  SHIFT - Dodge", 100.0f, 610.0f, 20, sf::Color(120, 120, 120));
}

void GameState::renderGameOver(sf::RenderWindow& window, int score) {
    drawText(window, "GAME OVER", 430.0f, 200.0f, 64, sf::Color(255, 50, 50));
    drawText(window, "Final Score: " + std::to_string(score), 480.0f, 320.0f, 36, sf::Color::White);
    drawText(window, "Press R to Restart", 460.0f, 400.0f, 28, sf::Color(180, 180, 255));
    drawText(window, "Press ESC to Menu", 470.0f, 450.0f, 28, sf::Color(150, 150, 150));
}

void GameState::renderVictory(sf::RenderWindow& window, int score) {
    drawText(window, "VICTORY!", 480.0f, 200.0f, 64, sf::Color(100, 255, 100));
    drawText(window, "You defeated the Boss!", 420.0f, 280.0f, 32, sf::Color::White);
    drawText(window, "Final Score: " + std::to_string(score), 480.0f, 350.0f, 36, sf::Color(255, 215, 0));
    drawText(window, "Press R to Play Again", 450.0f, 450.0f, 28, sf::Color(180, 180, 255));
    drawText(window, "Press ESC to Menu", 470.0f, 500.0f, 28, sf::Color(150, 150, 150));
}

void GameState::renderHUD(sf::RenderWindow& window, float playerHealth, float playerMaxHealth,
                          int score, int wave, int totalWaves) {
    // Player health bar
    sf::RectangleShape healthBarBg(sf::Vector2f(300.0f, 30.0f));
    healthBarBg.setPosition(sf::Vector2f(20.0f, 20.0f));
    healthBarBg.setFillColor(Constants::HEALTH_BAR_BG);
    healthBarBg.setOutlineThickness(2.0f);
    healthBarBg.setOutlineColor(sf::Color::White);
    
    float healthPercentage = playerHealth / playerMaxHealth;
    sf::RectangleShape healthBarFg(sf::Vector2f(296.0f * healthPercentage, 26.0f));
    healthBarFg.setPosition(sf::Vector2f(22.0f, 22.0f));
    healthBarFg.setFillColor(Constants::HEALTH_BAR_PLAYER);
    
    window.draw(healthBarBg);
    window.draw(healthBarFg);
    
    // Health text
    drawText(window, "HP: " + std::to_string(static_cast<int>(playerHealth)) + 
             "/" + std::to_string(static_cast<int>(playerMaxHealth)), 
             25.0f, 55.0f, 20, sf::Color::White);
    
    // Score
    drawText(window, "Score: " + std::to_string(score), 20.0f, 90.0f, 24, sf::Color(255, 215, 0));
    
    // Wave info
    if (wave <= totalWaves) {
        drawText(window, "Wave: " + std::to_string(wave) + "/" + std::to_string(totalWaves),
                 Constants::WINDOW_WIDTH - 200.0f, 20.0f, 28, sf::Color::White);
    } else {
        drawText(window, "BOSS FIGHT!", Constants::WINDOW_WIDTH - 220.0f, 20.0f, 32, 
                 sf::Color(255, 50, 50));
    }
    
    // Difficulty indicator
    std::string diffText;
    sf::Color diffColor;
    switch (difficulty) {
        case Difficulty::EASY:
            diffText = "EASY";
            diffColor = sf::Color(100, 255, 100);
            break;
        case Difficulty::MEDIUM:
            diffText = "MEDIUM";
            diffColor = sf::Color(255, 255, 100);
            break;
        case Difficulty::HARD:
            diffText = "HARD";
            diffColor = sf::Color(255, 100, 100);
            break;
    }
    drawText(window, diffText, Constants::WINDOW_WIDTH - 150.0f, 60.0f, 20, diffColor);
}

void GameState::handleMenuInput(const sf::Event& event) {
    if (const auto* keyPressed = event.getIf<sf::Event::KeyPressed>()) {
        switch (keyPressed->code) {
            case sf::Keyboard::Key::Num1:
                difficulty = Difficulty::EASY;
                break;
            case sf::Keyboard::Key::Num2:
                difficulty = Difficulty::MEDIUM;
                break;
            case sf::Keyboard::Key::Num3:
                difficulty = Difficulty::HARD;
                break;
            case sf::Keyboard::Key::Enter:
                currentState = GameStateType::PLAYING;
                break;
            default:
                break;
        }
    }
}

void GameState::drawText(sf::RenderWindow& window, const std::string& text,
                         float x, float y, unsigned int size, sf::Color color) {
    sf::Text sfText(font);
    sfText.setString(text);
    sfText.setCharacterSize(size);
    sfText.setFillColor(color);
    sfText.setPosition(sf::Vector2f(x, y));
    window.draw(sfText);
}
