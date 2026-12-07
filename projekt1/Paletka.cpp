#include "Paletka.h"
#include <algorithm>

Paletka::Paletka(float sx, float sy, float szerokosc, float wysokosc, float spredkosc)
    : x(sx), y(sy), szerokosc(szerokosc), wysokosc(wysokosc), predkosc(spredkosc) {
        shape.setSize({szerokosc, wysokosc});
        shape.setOrigin({szerokosc / 2.f, wysokosc / 2.f});
        shape.setPosition({x, y});
        shape.setFillColor(sf::Color::White);
    }

void Paletka::moveLeft() {
    shape.move({-predkosc, 0.f});
    x = shape.getPosition().x;
}

void Paletka::moveRight() {
    shape.move({predkosc, 0.f});
    x = shape.getPosition().x;
}

void Paletka::clampToBounds(float width) {
    x = std::clamp(x, szerokosc / 2.f, width - szerokosc / 2.f);
    shape.setPosition({x, y});
}

void Paletka::draw(sf::RenderTarget& target) const {
    target.draw(shape);
}

void Paletka::setPosition(float newX, float newY) {
    x = newX;
    y = newY;
    shape.setPosition({x, y});
}