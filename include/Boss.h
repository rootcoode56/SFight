#ifndef BOSS_H
#define BOSS_H

#include "Entity.h"
#include "Player.h"

class Boss : public Entity {
private:
    float aiTimer;
    float aiUpdateInterval;
    float difficultyMultiplier;
    bool enraged;

public:
    Boss(float x, float y, float difficulty);
    
    void update(float dt) override;
    void render(sf::RenderWindow& window) override;
    void attack() override;
    void takeDamage(float damage) override;
    
    void updateAI(Player& player, float dt);
    
private:
    void moveTowardsPlayer(Player& player, float dt);
    bool isInAttackRange(Player& player);
    void checkEnrage();
};

#endif
