#include <SFML/Graphics.hpp>
#include <iostream>
#include <optional>
#include <string>
#include "Game.h"
#include "Menu.h"
#include "GameSave.h"

enum class GameState
{
    Menu,
    Playing,
    Results,
    Exiting
};

int main()
{
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Gra arkanoid");
    window.setFramerateLimit(60);

    sf::Font font;
    if (!font.openFromFile("arial.ttf"))
    {
        std::cerr << "Nie mozna wczytac czcionki arial.ttf!" << std::endl;
    }

    sf::Text tekstWynik(font);
    tekstWynik.setCharacterSize(32);
    tekstWynik.setFillColor(sf::Color::Yellow);
    tekstWynik.setStyle(sf::Text::Bold);
    tekstWynik.setPosition({200.f, 220.f});

    sf::Text tekstPowrot(font);
    tekstPowrot.setCharacterSize(20);
    tekstPowrot.setFillColor(sf::Color::White);
    tekstPowrot.setString("Nacisnij ESC lub ENTER, aby wrocic do menu");
    tekstPowrot.setPosition({170.f, 290.f});

    Menu menu(window.getSize().x, window.getSize().y);
    Game game;
    GameState currentState = GameState::Menu;
    sf::Clock deltaClock;

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }

            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
            {
                switch (currentState)
                {
                    case GameState::Menu:
                        if (keyPressed->scancode == sf::Keyboard::Scancode::Up)
                        {
                            menu.przesunG();
                        }
                        else if (keyPressed->scancode == sf::Keyboard::Scancode::Down)
                        {
                            menu.przesunD();
                        }
                        else if (keyPressed->scancode == sf::Keyboard::Scancode::Enter)
                        {
                            switch (menu.getSelectedItem())
                            {
                                case 0:
                                    game.reset();
                                    currentState = GameState::Playing;
                                    break;
                                case 1:
                                {
                                    Gamestate state;
                                    if (state.loadFromFile("zapis.txt"))
                                    {
                                        game.reset(false);
                                        state.apply(game);
                                        currentState = GameState::Playing;
                                    }
                                    else
                                    {
                                        std::cout << "Nie udalo sie wczytac pliku zapis.txt!" << std::endl;
                                    }
                                    break;
                                }
                                case 2:
                                    currentState = GameState::Exiting;
                                    break;
                            }
                        }
                        break;

                    case GameState::Playing:
                        if (keyPressed->scancode == sf::Keyboard::Scancode::Escape)
                        {
                            currentState = GameState::Menu;
                        }
                        else if (keyPressed->scancode == sf::Keyboard::Scancode::F5)
                        {
                            Gamestate state;
                            state.capture(game.getPaletka(), game.getPilka(), game.getWynik(), game.getBloki());
                            if (state.saveToFile("zapis.txt"))
                            {
                                std::cout << "Gra zapisana!" << std::endl;
                            }
                        }
                        break;

                    case GameState::Results:
                        if (keyPressed->scancode == sf::Keyboard::Scancode::Escape || 
                            keyPressed->scancode == sf::Keyboard::Scancode::Enter)
                        {
                            currentState = GameState::Menu;
                        }
                        break;

                    case GameState::Exiting:
                        break;
                }
            }
        }

        sf::Time dt = deltaClock.restart();

        switch (currentState)
        {
            case GameState::Playing:
                game.update(dt);
                if (game.isKoniecGry())
                {
                    if (game.isWygrana())
                    {
                        tekstWynik.setString("Wygrana! Wynik: " + std::to_string(game.getWynik()));
                    }
                    else
                    {
                        tekstWynik.setString("Przegrana! Wynik: " + std::to_string(game.getWynik()));
                    }
                    currentState = GameState::Results;
                }
                break;

            case GameState::Exiting:
                window.close();
                break;

            default:
                break;
        }

        window.clear(sf::Color(20, 20, 30));

        switch (currentState)
        {
            case GameState::Menu:
                menu.draw(window);
                break;

            case GameState::Playing:
                game.render(window);
                break;

            case GameState::Results:
                window.draw(tekstWynik);
                window.draw(tekstPowrot);
                break;

            case GameState::Exiting:
                break;
        }

        window.display();
    }

    return 0;
}
