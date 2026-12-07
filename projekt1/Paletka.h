#pragma once
#include <SFML/Graphics.hpp>

class Paletka {
private:
    float x;
    float y;
    float szerokosc;
    float wysokosc;
    float predkosc;
    sf::RectangleShape shape;

public:
    Paletka(float sx, float sy, float szerokosc, float wysokosc, float spredkosc);

    void moveLeft();

    void moveRight();

    void clampToBounds(float width);

    void draw(sf::RenderTarget& target) const;

    float getX() const { return x; }
    float getY() const { return y; }
    float getSzerokosc() const { return szerokosc; }
    float getWysokosc() const { return wysokosc; }
    void setPosition(float newX, float newY);
};