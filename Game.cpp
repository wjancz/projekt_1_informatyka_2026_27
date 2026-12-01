#include "Game.h"

const std::array<sf::Color, 4> Stone::m_colorLUT = {
    sf::Color::Transparent,
    sf::Color::Red,
    sf::Color::Yellow,
    sf::Color::Blue
};

Game::Game()
    : window(sf::VideoMode({(unsigned)WIDTH, (unsigned)HEIGHT}), "Arkanoid test"),
      paletka(320.f, 440.f, 100.f, 20.f, 8.f),
      pilka(320.f, 300.f, 4.f, 3.f, 8.f)
{
    window.setFramerateLimit(60);

    const int ILOSC_KOLUMN = 6;
    const int ILOSC_WIERSZY = 7;
    const float ROZMIAR_BLOKU_Y = 25.f;
    const float ROZMIAR_BLOKU_X = (WIDTH - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;

    bloki.reserve(ILOSC_KOLUMN * ILOSC_WIERSZY);

    for (int y = 0; y < ILOSC_WIERSZY; y++) {
        for (int x = 0; x < ILOSC_KOLUMN; x++) {
            float posX = x * (ROZMIAR_BLOKU_X + 2.f);
            float posY = y * (ROZMIAR_BLOKU_Y + 2.f) + 50.f;
            int L = (y < 1) ? 3 : (y < 3) ? 2 : 1;

            bloki.emplace_back(sf::Vector2f(posX, posY),
                               sf::Vector2f(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y), L);
        }
    }
}

void Game::run() {
    while (window.isOpen()) {
        processEvents();
        sf::Time dt = deltaClock.restart();
        update(dt);
        render();
    }
}

void Game::processEvents() {
    while (const std::optional event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window.close();
        }
    }
}

void Game::update(sf::Time dt) {
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
        paletka.moveLeft();
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
        paletka.moveRight();
    }
    paletka.clampToBounds(WIDTH);

    pilka.move();
    pilka.collideWalls(WIDTH, HEIGHT);
    if (pilka.collidePaddle(paletka)) {
        std::cout << "HIT PADDLE\n";
    }

    for (auto& stone : bloki) {
        if (stone.isDestroyed()) continue;
        if (const auto intersection = stone.getGlobalBounds().findIntersection(pilka.getBounds())) {
            stone.trafienie();
            if (intersection->size.x < intersection->size.y) {
                pilka.bounceX();
            } else {
                pilka.bounceY();
            }
            break;
        }
    }

    bloki.erase(
        std::remove_if(bloki.begin(), bloki.end(), [](const Stone& s) { return s.isDestroyed(); }),
        bloki.end()
    );

    if (bloki.empty()) {
        std::cout << "WYGRANA! KONIEC GRY\n";
        window.close();
    }

    if (pilka.getY() - pilka.getRadius() > HEIGHT) {
        std::cout << "MISS! KONIEC GRY\n";
        window.close();
    }

    if (++klatka >= 10) {
        std::cout << "x=" << pilka.getX() << " y=" << pilka.getY()
                  << " vx=" << pilka.getVx() << " vy=" << pilka.getVy() << std::endl;
        klatka = 0;
    }
}

void Game::render() {
    window.clear(sf::Color(20, 20, 30));
    paletka.draw(window);
    pilka.draw(window);
    for (auto& stone : bloki) {
        stone.draw(window);
    }
    window.display();
}
