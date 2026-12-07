#include "Pilka.h"
#include "Paletka.h"
#include <algorithm>
#include <cmath>

Pilka::Pilka(float sx, float sy, float svx, float svy, float sradius){
        x = sx;
        y = sy;
        vx = svx;   
        vy = svy;
        radius = sradius;
        shape.setRadius(radius);
        shape.setOrigin({radius, radius});
        shape.setPosition({x, y});
        shape.setFillColor(sf::Color::White);
    }

void Pilka::move() {
    x += vx;
    y += vy;
    shape.setPosition({x, y});
}

void Pilka::bounceX() {
    vx = -vx;
}

void Pilka::bounceY() {
    vy = -vy;
}

void Pilka::collideWalls(float width, float height) {
    if (x - radius <= 0.f) {
        x = radius;
        bounceX();
    } else if (x + radius >= width) {
        x = width - radius;
        bounceX();
    }

    if (y - radius <= 0.f) {
        y = radius;
        bounceY();
    }
    shape.setPosition({x, y});
}

bool Pilka::collidePaddle(const Paletka& p) {
    const float pX = p.getX();
    const float pY = p.getY();
    const float pWidth = p.getSzerokosc();
    const float pHeight = p.getWysokosc();

    if (vy > 0.f &&
        x + radius >= pX - pWidth / 2.f &&
        x - radius <= pX + pWidth / 2.f &&
        y + radius >= pY - pHeight / 2.f &&
        y - radius <= pY + pHeight / 2.f) {
        vy = -std::abs(vy); 
        y = pY - pHeight / 2.f - radius; // zeby sie nie kleilo
        shape.setPosition({x, y});
        return true;
    }
    return false;
}
//ponizej nowe
bool Pilka::collideStone(Stone& stone) {
    if (stone.isDestroyed()) {
        return false;
    }

    const sf::Vector2f stonePosition = stone.getPosition();
    const sf::Vector2f stoneSize = stone.getSize();
    const float stoneLeft = stonePosition.x;
    const float stoneRight = stoneLeft + stoneSize.x;
    const float stoneTop = stonePosition.y;
    const float stoneBottom = stoneTop + stoneSize.y;

    if (x + radius < stoneLeft || x - radius > stoneRight ||
        y + radius < stoneTop || y - radius > stoneBottom) {
        return false;
    }

    const float overlapX = std::min(x + radius - stoneLeft, stoneRight - (x - radius));
    const float overlapY = std::min(y + radius - stoneTop, stoneBottom - (y - radius));

    if (overlapX < overlapY) {
        if (x < stoneLeft + stoneSize.x / 2.f) {
            x = stoneLeft - radius;
        } else {
            x = stoneRight + radius;
        }
        bounceX();
    } else {
        if (y < stoneTop + stoneSize.y / 2.f) {
            y = stoneTop - radius;
        } else {
            y = stoneBottom + radius;
        }
        bounceY();
    }

    shape.setPosition({x, y});
    stone.trafienie();
    return true;
}

void Pilka::draw(sf::RenderTarget& target) const {
    target.draw(shape);
}

void Pilka::setPosition(float newX, float newY) {
    x = newX;
    y = newY;
    shape.setPosition({x, y});
}

void Pilka::setVelocity(float newVx, float newVy) {
    vx = newVx;
    vy = newVy;
}