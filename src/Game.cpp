#include "Game.h"
#include <cmath>
#include <random>

Game::Game()
    : window(sf::VideoMode({Constants::WINDOW_WIDTH, Constants::WINDOW_HEIGHT}), 
             Constants::WINDOW_TITLE),
      currentWave(1), bossSpawned(false), spawnTimer(0.0f) {
    
    window.setFramerateLimit(60);
    createBackground();
}

void Game::run() {
    while (window.isOpen()) {
        float dt = clock.restart().asSeconds();
        
        // Cap delta time to prevent physics issues
        if (dt > 0.1f) dt = 0.1f;
        
        processEvents();
        update(dt);
        render();
    }
}

void Game::processEvents() {
    while (const auto event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window.close();
        }
        
        if (gameState.getCurrentState() == GameStateType::MENU) {
            gameState.handleMenuInput(*event);
            if (gameState.getCurrentState() == GameStateType::PLAYING) {
                resetGame();
            }
        }
        
        if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
            if (keyPressed->code == sf::Keyboard::Key::Escape) {
                if (gameState.getCurrentState() != GameStateType::MENU) {
                    gameState.setCurrentState(GameStateType::MENU);
                    resetGame();
                }
            }
            
            if (keyPressed->code == sf::Keyboard::Key::R) {
                if (gameState.getCurrentState() == GameStateType::GAME_OVER ||
                    gameState.getCurrentState() == GameStateType::VICTORY) {
                    resetGame();
                    gameState.setCurrentState(GameStateType::PLAYING);
                }
            }
        }
    }
}

void Game::update(float dt) {
    if (gameState.getCurrentState() == GameStateType::PLAYING) {
        updateGame(dt);
    }
}

void Game::render() {
    window.clear(Constants::BACKGROUND_COLOR);
    
    renderBackground();
    
    if (gameState.getCurrentState() == GameStateType::MENU) {
        gameState.renderMenu(window);
    }
    else if (gameState.getCurrentState() == GameStateType::PLAYING) {
        // Render entities
        if (player) player->render(window);
        
        for (auto& enemy : enemies) {
            if (enemy) enemy->render(window);
        }
        
        if (boss) boss->render(window);
        
        // Render HUD
        if (player) {
            gameState.renderHUD(window, player->getHealth(), player->getMaxHealth(),
                              player->getScore(), currentWave, Constants::TOTAL_WAVES);
        }
    }
    else if (gameState.getCurrentState() == GameStateType::GAME_OVER) {
        gameState.renderGameOver(window, player ? player->getScore() : 0);
    }
    else if (gameState.getCurrentState() == GameStateType::VICTORY) {
        gameState.renderVictory(window, player ? player->getScore() : 0);
    }
    
    window.display();
}

void Game::updateGame(float dt) {
    if (!player) return;
    
    player->update(dt);
    
    // Update enemies
    for (auto it = enemies.begin(); it != enemies.end();) {
        (*it)->update(dt);
        (*it)->updateAI(*player, dt);
        
        // Remove dead enemies
        if ((*it)->isDead()) {
            player->addScore(100);
            it = enemies.erase(it);
        } else {
            ++it;
        }
    }
    
    // Update boss
    if (boss) {
        boss->update(dt);
        boss->updateAI(*player, dt);
        
        if (boss->isDead()) {
            player->addScore(1000);
            gameState.setCurrentState(GameStateType::VICTORY);
            boss.reset();
        }
    }
    
    // Handle combat
    handleCombat();
    
    // Check wave completion and spawning
    checkWaveCompletion();
    
    // Check player death
    if (player->isDead()) {
        gameState.setCurrentState(GameStateType::GAME_OVER);
    }
}

void Game::handleCombat() {
    if (!player || player->isDead()) return;

    // Player attacks enemies and boss (once per swing)
    if (player->canDealHit()) {
        sf::FloatRect playerAttackZone = player->getBounds();
        float attackDir = player->isFacingRight() ? player->getAttackRange() : -player->getAttackRange();
        playerAttackZone.position.x += attackDir;

        for (auto& enemy : enemies) {
            if (!enemy->isDead() && playerAttackZone.findIntersection(enemy->getBounds()).has_value()) {
                enemy->takeDamage(player->getAttackDamage());
            }
        }
        if (boss && !boss->isDead() && playerAttackZone.findIntersection(boss->getBounds()).has_value()) {
            boss->takeDamage(player->getAttackDamage());
        }
        player->markHitDealt();
    }

    // Enemies attack player (once per swing)
    for (auto& enemy : enemies) {
        if (enemy->canDealHit()) {
            sf::FloatRect enemyAttackZone = enemy->getBounds();
            float attackDir = enemy->isFacingRight() ? enemy->getAttackRange() : -enemy->getAttackRange();
            enemyAttackZone.position.x += attackDir;

            if (enemyAttackZone.findIntersection(player->getBounds()).has_value()) {
                player->takeDamage(enemy->getAttackDamage());
            }
            enemy->markHitDealt();
        }
    }

    // Boss attacks player (once per swing)
    if (boss && boss->canDealHit()) {
        sf::FloatRect bossAttackZone = boss->getBounds();
        float attackDir = boss->isFacingRight() ? boss->getAttackRange() : -boss->getAttackRange();
        bossAttackZone.position.x += attackDir;

        if (bossAttackZone.findIntersection(player->getBounds()).has_value()) {
            player->takeDamage(boss->getAttackDamage());
        }
        boss->markHitDealt();
    }
}
    
    // Boss attacks player
    if (boss && boss->isAttacking()) {
        sf::FloatRect bossAttackZone = boss->getBounds();
        float attackDir = boss->isFacingRight() ? boss->getAttackRange() : -boss->getAttackRange();
        bossAttackZone.position.x += attackDir;
        
        if (bossAttackZone.findIntersection(player->getBounds()).has_value()) {
            player->takeDamage(boss->getAttackDamage());
        }
    }
}

void Game::spawnEnemies() {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<float> xDist(Constants::WINDOW_WIDTH * 0.6f, 
                                                 Constants::WINDOW_WIDTH - 100.0f);
    
    float difficulty = gameState.getDifficultyMultiplier();
    
    for (int i = 0; i < Constants::ENEMIES_PER_WAVE; ++i) {
        float x = xDist(gen);
        enemies.push_back(std::make_unique<Enemy>(x, Constants::GROUND_Y, difficulty));
    }
}

void Game::spawnBoss() {
    float difficulty = gameState.getDifficultyMultiplier();
    boss = std::make_unique<Boss>(Constants::WINDOW_WIDTH - 200.0f, Constants::GROUND_Y, difficulty);
    bossSpawned = true;
}

void Game::checkWaveCompletion() {
    if (enemies.empty() && !boss) {
        spawnTimer += clock.getElapsedTime().asSeconds();
        
        if (spawnTimer >= 2.0f) {
            spawnTimer = 0.0f;
            
            if (currentWave < Constants::TOTAL_WAVES) {
                currentWave++;
                spawnEnemies();
            } else if (!bossSpawned) {
                spawnBoss();
            }
        }
    }
}

void Game::resetGame() {
    player = std::make_unique<Player>(200.0f, Constants::GROUND_Y);
    enemies.clear();
    boss.reset();
    currentWave = 1;
    bossSpawned = false;
    spawnTimer = 0.0f;
    
    spawnEnemies();
}

void Game::createBackground() {
    // Create atmospheric background elements
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<float> xDist(0, Constants::WINDOW_WIDTH);
    std::uniform_real_distribution<float> yDist(0, Constants::GROUND_Y);
    std::uniform_real_distribution<float> sizeDist(20, 80);
    
    for (int i = 0; i < 15; ++i) {
        sf::RectangleShape rect;
        rect.setSize(sf::Vector2f(sizeDist(gen), sizeDist(gen)));
        rect.setPosition(sf::Vector2f(xDist(gen), yDist(gen)));
        rect.setFillColor(sf::Color(30, 30, 35, 50));
        rect.setOutlineThickness(1.0f);
        rect.setOutlineColor(sf::Color(50, 50, 55, 30));
        backgroundElements.push_back(rect);
    }
    
    // Ground line
    sf::RectangleShape ground;
    ground.setSize(sf::Vector2f(Constants::WINDOW_WIDTH, 5.0f));
    ground.setPosition(sf::Vector2f(0, Constants::GROUND_Y));
    ground.setFillColor(sf::Color(80, 80, 90));
    backgroundElements.push_back(ground);
}

void Game::renderBackground() {
    for (auto& element : backgroundElements) {
        window.draw(element);
    }
}
