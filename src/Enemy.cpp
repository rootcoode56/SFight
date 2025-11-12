#include "Enemy.h"
#include <cmath>
#include <cstdlib>

Enemy::Enemy(float x, float y, float difficulty)
    : Entity(x, y, 45.0f, 90.0f),
      aiTimer(0.0f), aiUpdateInterval(0.3f),
      difficultyMultiplier(difficulty) {
    
    maxHealth = Constants::ENEMY_MAX_HEALTH * difficultyMultiplier;
    currentHealth = maxHealth;
    speed = Constants::ENEMY_SPEED * difficultyMultiplier;
    attackDamage = Constants::ENEMY_ATTACK_DAMAGE * difficultyMultiplier;
    attackRange = Constants::ENEMY_ATTACK_RANGE;
    attackCooldown = Constants::ENEMY_ATTACK_COOLDOWN;
    
    body.setOutlineColor(Constants::ENEMY_OUTLINE);
    
    // Random starting position
    position.y = Constants::GROUND_Y;
    body.setPosition(position);
}

void Enemy::update(float dt) {
    Entity::update(dt);
    
    aiTimer += dt;
    
    // Slow down gradually
    velocity.x *= 0.9f;
}

void Enemy::render(sf::RenderWindow& window) {
    Entity::render(window);
}

void Enemy::attack() {
    setState(EntityState::ATTACKING);
    attackTimer = attackCooldown;
}

void Enemy::updateAI(Player& player, float dt) {
    if (state == EntityState::DEAD || state == EntityState::ATTACKING) return;
    
    if (aiTimer >= aiUpdateInterval) {
        aiTimer = 0.0f;
        
        if (isInAttackRange(player)) {
            if (attackTimer <= 0.0f && !player.isDead()) {
                attack();
            }
        } else {
            moveTowardsPlayer(player, dt);
        }
    }
}

void Enemy::moveTowardsPlayer(Player& player, float dt) {
    sf::Vector2f playerPos = player.getPosition();
    
    if (position.x < playerPos.x) {
        velocity.x = speed;
        facingRight = true;
        setState(EntityState::MOVING);
    } else {
        velocity.x = -speed;
        facingRight = false;
        setState(EntityState::MOVING);
    }
}

bool Enemy::isInAttackRange(Player& player) {
    sf::Vector2f playerPos = player.getPosition();
    float distance = std::abs(playerPos.x - position.x);
    return distance <= attackRange;
}
