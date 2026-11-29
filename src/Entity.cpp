#include "Entity.h"
#include <cmath>

Entity::Entity(float x, float y, float w, float h)
    : position(x, y), velocity(0.0f, 0.0f),
      maxHealth(100.0f), currentHealth(100.0f),
      speed(100.0f), attackDamage(10.0f), attackRange(50.0f),
      attackCooldown(1.0f), attackTimer(0.0f),
      state(EntityState::IDLE), stateTimer(0.0f),
      facingRight(true), onGround(false),
      animationTime(0.0f), animationSpeed(5.0f) {
    
    body.setSize(sf::Vector2f(w, h));
    body.setPosition(position);
    body.setFillColor(Constants::SHADOW_COLOR);
    body.setOutlineThickness(2.0f);
    body.setOutlineColor(Constants::OUTLINE_COLOR);
}

void Entity::update(float dt) {
    attackTimer -= dt;
    if (attackTimer < 0.0f) attackTimer = 0.0f;
    
    applyGravity(dt);
    updateState(dt);
    updateAnimation(dt);
    
    // Update position
    position += velocity * dt;
    
    // Ground collision
    if (position.y >= Constants::GROUND_Y) {
        position.y = Constants::GROUND_Y;
        velocity.y = 0.0f;
        onGround = true;
    } else {
        onGround = false;
    }
    
    // Keep within bounds
    if (position.x < 0.0f) position.x = 0.0f;
    if (position.x > Constants::WINDOW_WIDTH - body.getSize().x) {
        position.x = Constants::WINDOW_WIDTH - body.getSize().x;
    }
    
    body.setPosition(position);
}

void Entity::render(sf::RenderWindow& window) {
    window.draw(body);
}

void Entity::takeDamage(float damage) {
    if (state == EntityState::DEAD) return;
    
    currentHealth -= damage;
    if (currentHealth <= 0.0f) {
        currentHealth = 0.0f;
        setState(EntityState::DEAD);
    } else {
        setState(EntityState::HURT);
    }
}

sf::FloatRect Entity::getBounds() const {
    return body.getGlobalBounds();
}

void Entity::setState(EntityState newState) {
    state = newState;
    stateTimer = 0.0f;
    if (newState == EntityState::ATTACKING) {
        hitConsumed = false; 
    }
}

void Entity::applyGravity(float dt) {
    if (!onGround) {
        velocity.y += Constants::GRAVITY * dt;
    }
}

void Entity::updateAnimation(float dt) {
    animationTime += dt * animationSpeed;
    
    // Simple pulsing animation for attacking
    if (state == EntityState::ATTACKING) {
        float pulse = std::sin(animationTime * 10.0f) * 0.5f + 0.5f;
        body.setOutlineThickness(2.0f + pulse * 3.0f);
    } else {
        body.setOutlineThickness(2.0f);
    }
}

void Entity::updateState(float dt) {
    stateTimer += dt;
    
    switch (state) {
        case EntityState::ATTACKING:
            if (stateTimer >= 0.3f) {
                setState(EntityState::IDLE);
            }
            break;
        case EntityState::HURT:
            if (stateTimer >= 0.2f) {
                setState(EntityState::IDLE);
            }
            break;
        case EntityState::DEAD:
            // Stay dead
            break;
        default:
            break;
    }
}
