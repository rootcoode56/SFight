#include "Boss.h"
#include <cmath>

Boss::Boss(float x, float y, float difficulty)
    : Entity(x, y, 70.0f, 120.0f),
        aiTimer(0.0f), aiUpdateInterval(0.2f),
        difficultyMultiplier(difficulty), enraged(false) {
    
    maxHealth = Constants::BOSS_MAX_HEALTH * difficultyMultiplier;
    currentHealth = maxHealth;
    speed = Constants::BOSS_SPEED * difficultyMultiplier;
    attackDamage = Constants::BOSS_ATTACK_DAMAGE * difficultyMultiplier;
    attackRange = Constants::BOSS_ATTACK_RANGE;
    attackCooldown = Constants::BOSS_ATTACK_COOLDOWN;
    
    body.setOutlineColor(Constants::BOSS_OUTLINE);
    body.setOutlineThickness(3.0f);
    
    position.y = Constants::GROUND_Y;
    body.setPosition(position);
}

void Boss::update(float dt) {
    Entity::update(dt);
    
    aiTimer += dt;
    checkEnrage();
    
    // Boss moves more deliberately
    velocity.x *= 0.85f;
}

void Boss::render(sf::RenderWindow& window) {
    // Enraged boss glows
    if (enraged) {
        body.setOutlineThickness(4.0f + std::sin(animationTime * 5.0f) * 2.0f);
    }
    
    Entity::render(window);
}

void Boss::attack() {
    setState(EntityState::ATTACKING);
    attackTimer = attackCooldown;
}

void Boss::takeDamage(float damage) {
    Entity::takeDamage(damage);
    checkEnrage();
}

void Boss::updateAI(Player& player, float dt) {
    if (state == EntityState::DEAD || state == EntityState::ATTACKING) return;
    
    float updateInterval = enraged ? aiUpdateInterval * 0.7f : aiUpdateInterval;
    
    if (aiTimer >= updateInterval) {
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

void Boss::moveTowardsPlayer(Player& player, float dt) {
    sf::Vector2f playerPos = player.getPosition();
    
    float moveSpeed = enraged ? speed * 1.3f : speed;
    
    if (position.x < playerPos.x) {
        velocity.x = moveSpeed;
        facingRight = true;
        setState(EntityState::MOVING);
    } else {
        velocity.x = -moveSpeed;
        facingRight = false;
        setState(EntityState::MOVING);
    }
}

bool Boss::isInAttackRange(Player& player) {
    sf::Vector2f playerPos = player.getPosition();
    float distance = std::abs(playerPos.x - position.x);
    return distance <= attackRange;
}

void Boss::checkEnrage() {
    if (currentHealth <= maxHealth * 0.3f && !enraged) {
        enraged = true;
        attackCooldown *= 0.7f; // Attack faster when enraged
        body.setOutlineColor(sf::Color(255, 100, 0));
    }
}
