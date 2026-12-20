#include "menu.h"
#include <stdexcept>

Menu::Menu(float width, float height)
{
	if (!font.openFromFile("C:/Windows/Fonts/arial.ttf"))
		throw std::runtime_error("Nie mozna zaladowac czcionki Arial.");
    sf::Text t(font);
	t.setCharacterSize(28);
	t.setFillColor(sf::Color::Cyan);
	t.setString("Nowa gra");
	t.setPosition(sf::Vector2f(width / 3, height / (MAX_LICZBA_POZIOMOW + 1) * 1));
    menu.push_back(t);
	t.setFillColor(sf::Color::White);
	t.setString("Ostatnie wyniki");
	t.setPosition(sf::Vector2f(width / 3, height / (MAX_LICZBA_POZIOMOW + 1) * 2));
	menu.push_back(t);
	t.setFillColor(sf::Color::White);
	t.setString("Wczytaj ostatni zapis gry");
	t.setPosition(sf::Vector2f(width / 3, height / (MAX_LICZBA_POZIOMOW + 1) * 3));
    menu.push_back(t);
	t.setString("Wyjscie");
	t.setPosition(sf::Vector2f(width / 3, height / (MAX_LICZBA_POZIOMOW + 1) * 4));
	menu.push_back(t);
}

void Menu::draw(sf::RenderWindow &window)
{
	for (int i = 0; i < MAX_LICZBA_POZIOMOW; i++)
	{
		window.draw(menu[i]);
	}
}

void Menu::przesunG()
{
	menu[selectedItem].setFillColor(sf::Color::White);
	menu[selectedItem].setStyle(sf::Text::Regular);
	selectedItem = (selectedItem + MAX_LICZBA_POZIOMOW - 1) % MAX_LICZBA_POZIOMOW;
	menu[selectedItem].setFillColor(sf::Color::Cyan);
	menu[selectedItem].setStyle(sf::Text::Bold);
}

void Menu::przesunD()
{
	menu[selectedItem].setFillColor(sf::Color::White);
	menu[selectedItem].setStyle(sf::Text::Regular);
	selectedItem = (selectedItem + 1) % MAX_LICZBA_POZIOMOW;
	menu[selectedItem].setFillColor(sf::Color::Cyan);
	menu[selectedItem].setStyle(sf::Text::Bold);
}