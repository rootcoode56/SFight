#include "Player.h"
#include <SFML/Window/Keyboard.hpp>

Player::Player(float x, float y)
    : Entity(x, y, 50.0f, 100.0f),
      dodgeDuration(Constants::PLAYER_DODGE_DURATION),
      dodgeTimer(0.0f), isBlocking(false), score(0) {
    
    maxHealth = Constants::PLAYER_MAX_HEALTH;
    currentHealth = maxHealth;
    speed = Constants::PLAYER_SPEED;
    attackDamage = Constants::PLAYER_ATTACK_DAMAGE;
    attackRange = Constants::PLAYER_ATTACK_RANGE;
    attackCooldown = 0.5f;
    
    body.setOutlineColor(Constants::PLAYER_OUTLINE);
}

void Player::update(float dt) {
    Entity::update(dt);
    
    if (dodgeTimer > 0.0f) {
        dodgeTimer -= dt;
        if (dodgeTimer <= 0.0f) {
            dodgeTimer = 0.0f;
            if (state == EntityState::DODGING) {
                setState(EntityState::IDLE);
            }
        }
    }
    
    handleInput(dt);
}

void Player::render(sf::RenderWindow& window) {
    // Add transparency during dodge
    if (state == EntityState::DODGING) {
        sf::Color color = body.getFillColor();
        color.a = 100;
        body.setFillColor(color);
    } else {
        sf::Color color = body.getFillColor();
        color.a = 255;
        body.setFillColor(color);
    }
    
    Entity::render(window);
}

void Player::handleInput(float dt) {
    if (state == EntityState::DEAD || state == EntityState::ATTACKING) return;

    bool left  = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A);
    bool right = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D);

    if (left)  moveLeft(dt);
    if (right) moveRight(dt);

    // Stop when no movement key is held (keep the dash velocity while dodging)
    if (!left && !right && state != EntityState::DODGING) {
        velocity.x = 0.0f;
        if (state == EntityState::MOVING) {
            setState(EntityState::IDLE);
        }
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W) && onGround) {
        jump();
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space) && attackTimer <= 0.0f) {
        attack();
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LShift) && dodgeTimer <= 0.0f) {
        dodge();
    }

    block(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S));
}

void Player::moveLeft(float dt) {
    if (state == EntityState::BLOCKING || state == EntityState::DODGING) return;
    
    velocity.x = -speed;
    facingRight = false;
    if (state != EntityState::ATTACKING && onGround) {
        setState(EntityState::MOVING);
    }
}

void Player::moveRight(float dt) {
    if (state == EntityState::BLOCKING || state == EntityState::DODGING) return;
    
    velocity.x = speed;
    facingRight = true;
    if (state != EntityState::ATTACKING && onGround) {
        setState(EntityState::MOVING);
    }
}

void Player::jump() {
    if (state == EntityState::BLOCKING || state == EntityState::DODGING) return;
    
    velocity.y = -Constants::PLAYER_JUMP_STRENGTH;
    onGround = false;
}

void Player::dodge() {
    if (state == EntityState::BLOCKING || !onGround) return;
    
    setState(EntityState::DODGING);
    dodgeTimer = dodgeDuration;
    
    // Quick dash
    float dashDistance = facingRight ? Constants::PLAYER_DODGE_SPEED : -Constants::PLAYER_DODGE_SPEED;
    velocity.x = dashDistance;
}

void Player::block(bool blocking) {
    if (state == EntityState::ATTACKING || state == EntityState::DODGING || !onGround) {
        isBlocking = false;
        return;
    }
    
    isBlocking = blocking;
    if (blocking) {
        setState(EntityState::BLOCKING);
        velocity.x = 0.0f;
    } else if (state == EntityState::BLOCKING) {
        setState(EntityState::IDLE);
    }
}

void Player::attack() {
    if (state == EntityState::BLOCKING || state == EntityState::DODGING) return;
    
    setState(EntityState::ATTACKING);
    attackTimer = attackCooldown;
}

void Player::takeDamage(float damage) {
    if (state == EntityState::DODGING) return; // Invulnerable during dodge
    
    if (state == EntityState::BLOCKING) {
        damage *= 0.3f; // Block reduces damage by 70%
    }
    
    Entity::takeDamage(damage);
}

void Player::reset() {
    currentHealth = maxHealth;
    position = sf::Vector2f(200.0f, Constants::GROUND_Y);
    velocity = sf::Vector2f(0.0f, 0.0f);
    setState(EntityState::IDLE);
    dodgeTimer = 0.0f;
    attackTimer = 0.0f;
    isBlocking = false;
    score = 0;
}
