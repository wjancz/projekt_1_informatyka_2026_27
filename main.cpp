#include <SFML/Graphics.hpp>
#include <iostream>
#include <optional>
#include "Game.h"
#include "Menu.h"
#include "GameState.h"

enum class GameState
{
    Menu,
    Playing,
    Scores,
    Exiting
};

int main()
{
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Arkanoid");
    window.setFramerateLimit(60);

    Menu menu(static_cast<float>(window.getSize().x), static_cast<float>(window.getSize().y));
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
                                    currentState = GameState::Playing;
                                    break;
                                case 1:
                                {
                                    Gamestate state;
                                    if (state.loadFromFile("zapis.txt"))
                                    {
                                        state.apply(game.getPaletka(), game.getPilka(), game.getBloki());
                                        currentState = GameState::Playing;
                                    }
                                    else
                                    {
                                        std::cout << "Blad: nie udalo sie wczytac pliku zapis.txt!" << std::endl;
                                    }
                                    break;
                                }
                                case 2:
                                    currentState = GameState::Scores;
                                    std::cout << "Ostatnie wyniki (nacisnij ESC aby wrocic)\n";
                                    break;
                                case 3:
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
                            state.capture(game.getPaletka(), game.getPilka(), game.getBloki());
                            if (state.saveToFile("zapis.txt"))
                            {
                                std::cout << "Gra zapisana!" << std::endl;
                            }
                        }
                        break;

                    case GameState::Scores:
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
                    currentState = GameState::Exiting;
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

            case GameState::Scores:
            case GameState::Exiting:
                break;
        }

        window.display();
    }

    return 0;
}