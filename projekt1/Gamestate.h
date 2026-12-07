#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include "stone.h"

class Paletka;
class Pilka;

class Gamestate {
    private:
        sf::Vector2f paddlePosition; // pozycja paletki.
        sf::Vector2f ballPosition;// pozycja piłki.
        sf::Vector2f ballVelocity; // wektor prędkości piłki (niezbędny, by po wczytaniu piłka leciała w tę samą stronę).
        std::vector<BlockData> blocks; // lista stanów wszystkich klocków.
    
    public:
        void capture(const Paletka&, const Pilka&, const std::vector<Stone>&);
        void print() const;
        void savetofile(const std::string& filename) const;
        bool loadFromFile(const std::string& filename);
        void applyToGamestate(Paletka&, Pilka&, std::vector<Stone>&) const;
};