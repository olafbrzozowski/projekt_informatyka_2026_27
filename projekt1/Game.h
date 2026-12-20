#include <SFML/Graphics.hpp>
#include "stone.h"
#include <cstddef>
#include <optional>
#include <vector>
#include "Paletka.h"
#include "Pilka.h"
#include "menu.h"

class Game {
    private:
        enum class Screen {
            Menu,
            Playing,
            Results
        };

        static constexpr float WIDTH = 640.f;
        static constexpr float HEIGHT = 480.f;
        static constexpr int BLOCK_COLUMNS = 6;
        static constexpr int BLOCK_ROWS = 7;
        static constexpr std::size_t MAX_SAVED_RESULTS = 5;

        sf::RenderWindow m_window;
        sf::Clock m_deltaClock;
        Paletka m_paletka;
        Pilka m_pilka;
        std::vector<Stone> m_bloki;
        std::vector<int> m_results;
        int m_score = 0;
        Menu m_menu;
        Screen m_screen = Screen::Menu;

    public:
        Game();

        void run();

        void processEvents();

        void update(sf::Time dt);

        void render();

    private:
        void resetGame();
        void setupBlocks();
        void loadResults();
        void saveResult();
        bool writeResults(const std::vector<int>& results);
        void renderResults();
};  