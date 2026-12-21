#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>

#define MAX_LICZBA_POZIOMOW 3

class Menu
{
private:
	sf::Font font;
	std::vector<sf::Text> menu; 
	int selectedItem = 0;

public:
	Menu(float width, float height);
	~Menu() {};
	void przesunG(); 
	void przesunD(); 
	int getSelectedItem() const { return selectedItem; } 
	void draw(sf::RenderWindow& window); 
};

Menu::Menu(float width, float height)
{
	// laduj czcionke
	if (!font.openFromFile("arial.ttf"))
	{
		std::cerr << "BLAD: Nie mozna wczytac czcionki arial.ttf!" << std::endl;
		return;
	}
	sf::Text t(font); 
	t.setFont(font);
	t.setFillColor(sf::Color::Cyan);
	t.setStyle(sf::Text::Bold);
	t.setString("Nowa gra");
	t.setPosition(sf::Vector2f(width / 3.f, height / (MAX_LICZBA_POZIOMOW + 1) * 1.f));
	menu.push_back(t);

	t.setFont(font);
	t.setFillColor(sf::Color::White);
	t.setStyle(sf::Text::Regular);
	t.setString("Wczytaj gre");
	t.setPosition(sf::Vector2f(width / 3.f, height / (MAX_LICZBA_POZIOMOW + 1) * 2.f));
	menu.push_back(t);

	t.setFont(font);
	t.setFillColor(sf::Color::White);
	t.setStyle(sf::Text::Regular);
	t.setString("Wyjscie");
	t.setPosition(sf::Vector2f(width / 3.f, height / (MAX_LICZBA_POZIOMOW + 1) * 3.f));
	menu.push_back(t);
}

void Menu::draw(sf::RenderWindow& window)
{
	for (size_t i = 0; i < menu.size(); i++)
	{
		window.draw(menu[i]);
	}
}

void Menu::przesunG()
{
	if (menu.empty()) return;
	if (selectedItem >= 0 && selectedItem < (int)menu.size())
	{
		menu[selectedItem].setFillColor(sf::Color::White);
		menu[selectedItem].setStyle(sf::Text::Regular);
		selectedItem--;
		if (selectedItem < 0)
			selectedItem = (int)menu.size() - 1;
		menu[selectedItem].setFillColor(sf::Color::Cyan);
		menu[selectedItem].setStyle(sf::Text::Bold);
	}
}

void Menu::przesunD()
{
	if (menu.empty()) return;
	if (selectedItem >= 0 && selectedItem < (int)menu.size())
	{
		menu[selectedItem].setFillColor(sf::Color::White);
		menu[selectedItem].setStyle(sf::Text::Regular);
		selectedItem++;
		if (selectedItem >= (int)menu.size())
			selectedItem = 0;
		menu[selectedItem].setFillColor(sf::Color::Cyan);
		menu[selectedItem].setStyle(sf::Text::Bold);
	}
}
