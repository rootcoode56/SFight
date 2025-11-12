#ifndef GAMESTATE_H
#define GAMESTATE_H

#include <SFML/Graphics.hpp>
#include "Constants.h"

class GameState {
private:
    GameStateType currentState;
    Difficulty difficulty;
    sf::Font font;
    
public:
    GameState();
    
    GameStateType getCurrentState() const { return currentState; }
    Difficulty getDifficulty() const { return difficulty; }
    
    void setCurrentState(GameStateType state) { currentState = state; }
    void setDifficulty(Difficulty diff) { difficulty = diff; }
    
    float getDifficultyMultiplier() const;
    
    void renderMenu(sf::RenderWindow& window);
    void renderGameOver(sf::RenderWindow& window, int score);
    void renderVictory(sf::RenderWindow& window, int score);
    void renderHUD(sf::RenderWindow& window, float playerHealth, float playerMaxHealth, 
                int score, int wave, int totalWaves);
    
    void handleMenuInput(const sf::Event& event);
    
private:
    void drawText(sf::RenderWindow& window, const std::string& text, 
                  float x, float y, unsigned int size, sf::Color color);
};

#endif
