#include "Game.h"
#include "Gamestate.h"
#include <algorithm>
#include <fstream>
#include <SFML/Graphics.hpp>
#include <iostream>
#include <sstream>
#include <string>

Game::Game()
    : m_window(sf::VideoMode({640u, 480u}), "Arkanoid test"),
      m_paletka(320.f, 440.f, 100.f, 20.f, 8.f),
      m_pilka(320.f, 200.f, 4.f, 3.f, 8.f),
      m_menu(WIDTH, HEIGHT)
{
    m_window.setFramerateLimit(60);
    setupBlocks();
    loadResults();
}

void Game::run()
{
    while (m_window.isOpen()) {
        processEvents();

        update(m_deltaClock.restart());

        render();
    }
}

void Game::processEvents()
{
    while (const std::optional event = m_window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            if (m_screen == Screen::Playing) {
                finishGame('L');
            }
            m_window.close();
        }

        if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
            if (m_screen == Screen::Menu) {
                if (keyPressed->scancode == sf::Keyboard::Scancode::Up) {
                    m_menu.przesunG();
                } else if (keyPressed->scancode == sf::Keyboard::Scancode::Down) {
                    m_menu.przesunD();
                } else if (keyPressed->scancode == sf::Keyboard::Scancode::Enter) {
                    if (m_menu.getSelectedItem() == 0) {
                        resetGame();
                        m_screen = Screen::Playing;
                    } else if (m_menu.getSelectedItem() == 1) {
                        loadResults();
                        m_screen = Screen::Results;
                    } else if (m_menu.getSelectedItem() == 2) {
                        Gamestate gamestate;
                        if (gamestate.loadFromFile("gamestate.txt")) {
                            gamestate.applyToGamestate(m_paletka, m_pilka, m_bloki);
                            m_score = BLOCK_COLUMNS * BLOCK_ROWS -
                                      static_cast<int>(m_bloki.size());
                            m_hasLastResult = false;
                            m_screen = Screen::Playing;
                            if (std::all_of(m_bloki.begin(), m_bloki.end(),
                                    [](const Stone& stone) {
                                        return stone.isDestroyed();
                                    })) {
                                finishGame('W');
                            }
                        }
                    } else {
                        m_window.close();
                    }
                }
            } else if (m_screen == Screen::Results) {
                if (keyPressed->scancode == sf::Keyboard::Scancode::Enter ||
                    keyPressed->scancode == sf::Keyboard::Scancode::Escape) {
                    m_screen = Screen::Menu;
                }
            } else if (keyPressed->scancode == sf::Keyboard::Scancode::Escape) {
                finishGame('L');
            }
        }
    }
}

void Game::update(sf::Time dt)
{
    if (m_screen != Screen::Playing)
        return;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
        m_paletka.moveLeft();
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
        m_paletka.moveRight();
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::P)) {
        Gamestate gamestate;
        gamestate.capture(m_paletka, m_pilka, m_bloki);
        gamestate.print();
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::O)) {
        bool czyWciskany = true;
        while (czyWciskany) {
            if (!sf::Keyboard::isKeyPressed(sf::Keyboard::Key::O)) {
                czyWciskany = false;
            }
        }
        Gamestate gamestate;
        gamestate.capture(m_paletka, m_pilka, m_bloki);
        gamestate.savetofile("gamestate.txt");
    }

    m_paletka.clampToBounds(WIDTH);
    m_pilka.move();
    m_pilka.collideWalls(WIDTH, HEIGHT);
    for (Stone& stone : m_bloki) {
        if (m_pilka.collideStone(stone)) {
            if (stone.isDestroyed()) {
                ++m_score;
            }
            break;
        }
    }
    if (m_pilka.collidePaddle(m_paletka)) {
        std::cout << "HIT PADDLE\n";
    }

    if (std::all_of(m_bloki.begin(), m_bloki.end(),
            [](const Stone& stone) {
                return stone.isDestroyed();
            })) {
        finishGame('W');
        return;
    }

    if (m_pilka.getY() - m_pilka.getRadius() > HEIGHT) {
        std::cout << "MISS! KONIEC GRY\n";
        finishGame('L');
    }
}

void Game::render()
{
    m_window.clear(sf::Color(20, 20, 30));
    if (m_screen == Screen::Menu) {
        m_menu.draw(m_window);
    } else if (m_screen == Screen::Playing) {
        m_paletka.draw(m_window);
        m_pilka.draw(m_window);
        for (const Stone& b : m_bloki) {
            b.draw(m_window);
        }
    } else {
        renderResults();
    }
    m_window.display();
}

void Game::setupBlocks() {
    m_bloki.clear();
    const float blockHeight = 25.f;
    const float blockWidth =
        (WIDTH - (BLOCK_COLUMNS - 1) * 2.f) / BLOCK_COLUMNS;

    for (int y = 0; y < BLOCK_ROWS; y++) {
        for (int x = 0; x < BLOCK_COLUMNS; x++) {
            const float posX = x * (blockWidth + 2.f);
            const float posY = y * (blockHeight + 2.f);
            const int health = (y == 0) ? 3 : (y < 3) ? 2 : 1;
            m_bloki.emplace_back(sf::Vector2f(posX, posY),
                                 sf::Vector2f(blockWidth, blockHeight), health);
        }
    }
}

void Game::resetGame() {
    m_score = 0;
    m_hasLastResult = false;
    m_paletka.setPosition(320.f, 440.f);
    m_pilka.setPosition(320.f, 200.f);
    m_pilka.setVelocity(4.f, 3.f);
    setupBlocks();
}

void Game::loadResults() {
    std::ifstream file("results.txt");
    if (!file.is_open()) {
        m_results.clear();
        return;
    }

    m_results.clear();
    std::string line;
    while (std::getline(file, line)) {
        std::istringstream row(line);
        Result result{0, 'L'};
        if (row >> result.score) {
            row >> result.status;
            m_results.push_back(result);
        }
    }
    if (m_results.size() > MAX_SAVED_RESULTS) {
        m_results.erase(m_results.begin(),
                        m_results.end() - MAX_SAVED_RESULTS);
        writeResults(m_results);
    }
}

void Game::finishGame(char status) {
    saveResult(status);
    m_screen = Screen::Results;
    std::cout << (status == 'W' ? "WYGRANA!\n" : "PRZEGRANA!\n");
}

void Game::saveResult(char status) {
    m_lastResult = {m_score, status};
    m_hasLastResult = true;

    std::vector<Result> recentResults = m_results;
    recentResults.push_back(m_lastResult);
    while (recentResults.size() > MAX_SAVED_RESULTS) {
        recentResults.erase(recentResults.begin());
    }
    if (writeResults(recentResults)) {
        m_results = recentResults;
    }
}

bool Game::writeResults(const std::vector<Result>& results) {
    std::ofstream file("results.txt", std::ios::trunc);
    if (!file.is_open()) {
        std::cerr << "Nie mozna zapisac wyniku do pliku results.txt.\n";
        return false;
    }

    for (const Result& result : results) {
        file << result.score << ' ' << result.status << '\n';
    }
    file.close();
    if (!file) {
        std::cerr << "Blad podczas zapisywania wynikow do pliku results.txt.\n";
        return false;
    }
    return true;
}

void Game::renderResults() {
    sf::Text text(m_menu.getFont());
    std::ostringstream resultsText;
    if (m_hasLastResult) {
        resultsText << "Runda: "
                    << (m_lastResult.status == 'W'
                            ? "WYGRANA"
                            : "PRZEGRANA")
                    << " (" << m_lastResult.score << " klockow)\n\n";
    }

    if (m_results.empty()) {
        resultsText << "Brak zapisanych wynikow.";
    } else {
        resultsText << "Ostatnie wyniki:\n\n";
        const std::size_t firstResult = m_results.size() > MAX_SAVED_RESULTS
            ? m_results.size() - MAX_SAVED_RESULTS
            : 0;
        for (std::size_t i = m_results.size(); i > firstResult; --i) {
            const Result& result = m_results[i - 1];
            resultsText << result.score << ' '
                        << (result.status == 'W' ? "W - WYGRANA" : "L - PRZEGRANA")
                        << '\n';
        }
    }
    resultsText << "\nEnter lub Escape - powrot do menu";
    text.setString(resultsText.str());
    text.setCharacterSize(20);
    text.setFillColor(sf::Color::White);
    text.setPosition(sf::Vector2f(60.f, 75.f));
    m_window.draw(text);
}