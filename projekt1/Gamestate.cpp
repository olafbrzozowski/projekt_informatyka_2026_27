#include "Gamestate.h"
#include "Game.h"
#include <iostream>
#include <fstream>

void Gamestate::capture(const Paletka& paddle, const Pilka& ball, const std::vector<Stone>& stones) {
    
            paddlePosition = {paddle.getX(), paddle.getY()};
            ballPosition = {ball.getX(), ball.getY()};
            ballVelocity = {ball.getVx(), ball.getVy()};

            blocks.clear();
            for (const Stone& block : stones) {
                BlockData blockData;
                const sf::Vector2f position = block.getPosition();
                const sf::Vector2f size = block.getSize();
                blockData.x = position.x;
                blockData.y = position.y;
                blockData.rozmiarX = size.x;
                blockData.rozmiarY = size.y;
                blockData.hp = 0;
                block.getHP(blockData.hp);
                blocks.push_back(blockData);
            }
        }

void Gamestate::print() const {
            std::cout << "Stan gry:\n";
            std::cout << "Pozycja paletki: (" << paddlePosition.x << ", " << paddlePosition.y << ")\n";
            std::cout << "Pozycja pilki: (" << ballPosition.x << ", " << ballPosition.y << ")\n";
            std::cout << "Predkosc pilki (vx, vy): (" << ballVelocity.x << ", " << ballVelocity.y << ")\n";
            std::cout << "Bloki:\n";
            for (const BlockData& block : blocks) {
                std::cout << "  Pozycja bloku: (" << block.x << ", " << block.y << "), HP: " << block.hp << ", Rozmiar: (" << block.rozmiarX << ", " << block.rozmiarY << ")\n";
            }
        }

void Gamestate::savetofile(const std::string& filename) const {
            std::ofstream file(filename);
            std::cout << "Stan gry zapisany!:\n";
            file << paddlePosition.x << " " << paddlePosition.y << "\n";
            file << ballPosition.x << " " << ballPosition.y << " " << ballVelocity.x << " " << ballVelocity.y << "\n";
            file << blocks.size() << "\n";
            for (const BlockData& block : blocks) {
                file << block.x << " " << block.y << " " << block.rozmiarX << " " << block.rozmiarY << " " << block.hp << "\n";
            }
    }

bool Gamestate::loadFromFile(const std::string& filename){
            std::ifstream file(filename);
            if (!file.is_open()) {
                std::cout << "Nie mozna otworzyc pliku: " << filename << "\n";
                return false;
            }
            blocks.clear();
            file >> paddlePosition.x >> paddlePosition.y;
            file >> ballPosition.x >> ballPosition.y >> ballVelocity.x >> ballVelocity.y;
            int iloscBlokow;
            file >> iloscBlokow;
            for (int i = 0; i < iloscBlokow; i++) {
                BlockData block;
                file >> block.x >> block.y >> block.rozmiarX >> block.rozmiarY >> block.hp;
                blocks.push_back(block);
            }
            std::cout << "Stan gry wczytany" << "\n";
            return true;
}

void Gamestate::applyToGamestate(Paletka& paddle, Pilka& ball, std::vector<Stone>& bloki) const {
    paddle.setPosition(paddlePosition.x, paddlePosition.y);
    ball.setPosition(ballPosition.x, ballPosition.y);
    ball.setVelocity(ballVelocity.x, ballVelocity.y);

    bloki.clear();
    for (const BlockData& block : blocks) {
        if (block.hp > 0) {
            bloki.push_back(Stone(
                sf::Vector2f(block.x, block.y),
                sf::Vector2f(block.rozmiarX, block.rozmiarY),
                block.hp
            ));
        }
    }
}