#ifndef GAME_H
#define GAME_H

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <vector>
#include <memory>
#include "Player.h"
#include "Enemy.h"
#include "Boss.h"
#include "GameState.h"

class Game {
private:
    sf::RenderWindow window;
    sf::Clock clock;
    GameState gameState;
    
    std::unique_ptr<Player> player;
    std::vector<std::unique_ptr<Enemy>> enemies;
    std::unique_ptr<Boss> boss;
    
    int currentWave;
    bool bossSpawned;
    float spawnTimer;
    
    // Background elements
    std::vector<sf::RectangleShape> backgroundElements;

public:
    Game();
    
    void run();
    
private:
    void processEvents();
    void update(float dt);
    void render();
    
    void updateGame(float dt);
    void handleCombat();
    void spawnEnemies();
    void spawnBoss();
    void checkWaveCompletion();
    void resetGame();
    
    void createBackground();
    void renderBackground();
};

#endif
