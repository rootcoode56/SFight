#ifndef ENEMY_H
#define ENEMY_H

#include "Entity.h"
#include "Player.h"

class Enemy : public Entity {
private:
    float aiTimer;
    float aiUpdateInterval;
    float difficultyMultiplier;

public:
    Enemy(float x, float y, float difficulty);
    
    void update(float dt) override;
    void render(sf::RenderWindow& window) override;
    void attack() override;
    
    void updateAI(Player& player, float dt);
    
private:
    void moveTowardsPlayer(Player& player, float dt);
    bool isInAttackRange(Player& player);
};

#endif
