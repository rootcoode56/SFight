#ifndef ENTITY_H
#define ENTITY_H

#include <SFML/Graphics.hpp>
#include "Constants.h"

class Entity {
protected:
    sf::RectangleShape body;
    sf::Vector2f velocity;
    sf::Vector2f position;
    
    float maxHealth;
    float currentHealth;
    float speed;
    float attackDamage;
    float attackRange;
    float attackCooldown;
    float attackTimer;
    
    EntityState state;
    float stateTimer;
    bool facingRight;
    bool onGround;

    bool hitConsumed = false; 
    
    // Animation
    float animationTime;
    float animationSpeed;

public:
    Entity(float x, float y, float w, float h);
    virtual ~Entity() = default;
    
    virtual void update(float dt);
    virtual void render(sf::RenderWindow& window);
    virtual void takeDamage(float damage);
    virtual void attack() = 0;
    
    // Getters
    sf::FloatRect getBounds() const;
    sf::Vector2f getPosition() const { return position; }
    float getHealth() const { return currentHealth; }
    float getMaxHealth() const { return maxHealth; }
    EntityState getState() const { return state; }
    bool isDead() const { return state == EntityState::DEAD; }
    bool isAttacking() const { return state == EntityState::ATTACKING; }
    bool isBlocking() const { return state == EntityState::BLOCKING; }
    bool isFacingRight() const { return facingRight; }
    float getAttackRange() const { return attackRange; }
    float getAttackDamage() const { return attackDamage; }
    bool canDealHit() const { return isAttacking() && !hitConsumed; }   
    void markHitDealt() { hitConsumed = true; }                        
    
    // Setters
    void setState(EntityState newState);
    void setFacingRight(bool facing) { facingRight = facing; }
    
protected:
    void applyGravity(float dt);
    void updateAnimation(float dt);
    virtual void updateState(float dt);
};

#endif
