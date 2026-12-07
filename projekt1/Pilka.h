#pragma once
#include <SFML/Graphics.hpp>
#include "stone.h"

class Paletka;

class Pilka {
private:
    float x;
    float y;
    float vx;
    float vy;
    float radius;
    sf::CircleShape shape;

public:
    Pilka(float sx, float sy, float svx, float svy, float sradius);

    void move();

    void bounceX();

    void bounceY();

    void collideWalls(float width, float height);

    bool collidePaddle(const Paletka& p);
    //ponizej nowe
    bool collideStone(Stone& stone);

    void draw(sf::RenderTarget& target) const;

    void setPosition(float newX, float newY);

    void setVelocity(float newVx, float newVy);

    float getX() const { return x; }
    float getY() const { return y; }
    float getVx() const { return vx; }
    float getVy() const { return vy; }
    float getRadius() const { return radius; }
};