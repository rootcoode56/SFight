#ifndef CONSTANTS_H
#define CONSTANTS_H

#include <SFML/Graphics.hpp>

namespace Constants {
    // Window settings
    const unsigned int WINDOW_WIDTH = 1280;
    const unsigned int WINDOW_HEIGHT = 720;
    const std::string WINDOW_TITLE = "Shadow Fight";

    // Game settings
    const float GRAVITY = 980.0f;
    const float GROUND_Y = 600.0f;
    
    // Player settings
    const float PLAYER_SPEED = 300.0f;
    const float PLAYER_JUMP_STRENGTH = 450.0f;
    const float PLAYER_MAX_HEALTH = 100.0f;
    const float PLAYER_ATTACK_DAMAGE = 15.0f;
    const float PLAYER_ATTACK_RANGE = 80.0f;
    const float PLAYER_DODGE_SPEED = 500.0f;
    const float PLAYER_DODGE_DURATION = 0.3f;
    
    // Enemy settings - Base values (multiplied by difficulty)
    const float ENEMY_SPEED = 150.0f;
    const float ENEMY_MAX_HEALTH = 50.0f;
    const float ENEMY_ATTACK_DAMAGE = 10.0f;
    const float ENEMY_ATTACK_RANGE = 70.0f;
    const float ENEMY_ATTACK_COOLDOWN = 2.0f;
    
    // Boss settings
    const float BOSS_SPEED = 120.0f;
    const float BOSS_MAX_HEALTH = 200.0f;
    const float BOSS_ATTACK_DAMAGE = 20.0f;
    const float BOSS_ATTACK_RANGE = 90.0f;
    const float BOSS_ATTACK_COOLDOWN = 1.5f;
    
    // Difficulty multipliers
    const float EASY_MULTIPLIER = 0.7f;
    const float MEDIUM_MULTIPLIER = 1.0f;
    const float HARD_MULTIPLIER = 1.5f;
    
    // Wave settings
    const int ENEMIES_PER_WAVE = 3;
    const int TOTAL_WAVES = 3;
    
    // Colors
    const sf::Color BACKGROUND_COLOR = sf::Color(15, 15, 20);
    const sf::Color SHADOW_COLOR = sf::Color(0, 0, 0);
    const sf::Color OUTLINE_COLOR = sf::Color(150, 150, 150, 200);
    const sf::Color PLAYER_OUTLINE = sf::Color(100, 150, 255);
    const sf::Color ENEMY_OUTLINE = sf::Color(255, 50, 50);
    const sf::Color BOSS_OUTLINE = sf::Color(200, 0, 0);
    const sf::Color HEALTH_BAR_BG = sf::Color(50, 50, 50);
    const sf::Color HEALTH_BAR_FG = sf::Color(220, 50, 50);
    const sf::Color HEALTH_BAR_PLAYER = sf::Color(50, 220, 50);
}

enum class EntityState {
    IDLE,
    MOVING,
    ATTACKING,
    BLOCKING,
    DODGING,
    HURT,
    DEAD
};

enum class GameStateType {
    MENU,
    PLAYING,
    GAME_OVER,
    VICTORY
};

enum class Difficulty {
    EASY,
    MEDIUM,
    HARD
};

#endif
