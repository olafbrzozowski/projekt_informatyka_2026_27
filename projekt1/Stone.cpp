#include <SFML/Graphics.hpp>
#include "stone.h"
#include <array>

const std::array<sf::Color, 4> Stone::m_colorLUT = {
    sf::Color::Transparent,
    sf::Color::Red,
    sf::Color::Yellow,
    sf::Color::Blue
};

Stone::Stone(sf::Vector2f startPos, sf::Vector2f rozmiar, int L)
    : m_punktyZycia(L), m_jestZniszczony(false){
        this->setPosition(startPos);
        this->setSize(rozmiar);
        setOutlineThickness(1.f);
        aktualizujKolor();
    }

void Stone::trafienie(){
    if(m_jestZniszczony == true) return;
    m_punktyZycia--;
    aktualizujKolor();
    if(m_punktyZycia <= 0){
        m_jestZniszczony = true;
    }
}

void Stone::aktualizujKolor(){
    if(m_punktyZycia >= 0 && m_punktyZycia <= 4){
        this->setFillColor(m_colorLUT[m_punktyZycia]);
    }
}

void Stone::draw(sf::RenderTarget &target) const
{
    if(m_jestZniszczony == false){
        target.draw(*this);
    }
}

bool Stone::isDestroyed() const
        {
            return m_jestZniszczony;
        }

void Stone::getHP(int& hp) const {
            hp = m_punktyZycia;
        }
        