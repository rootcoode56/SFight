#ifndef PLAYER_H
#define PLAYER_H

#include "Entity.h"

class Player : public Entity {
private:
    float dodgeDuration;
    float dodgeTimer;
    bool isBlocking;
    int score;

public:
    Player(float x, float y);
    
    void update(float dt) override;
    void render(sf::RenderWindow& window) override;
    void attack() override;
    void takeDamage(float damage) override;
    
    void handleInput(float dt);
    void moveLeft(float dt);
    void moveRight(float dt);
    void jump();
    void dodge();
    void block(bool blocking);
    
    void addScore(int points) { score += points; }
    int getScore() const { return score; }
    void reset();
};

#endif
