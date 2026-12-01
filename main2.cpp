#include <SFML/Graphics.hpp>
#include <iostream>
#include <cmath>
#include <optional>
#include <array>
#include <vector>
#include <algorithm>

class Paletka {
private:
float x;
float y;
float szerokosc;
float wysokosc;
float predkosc;
sf::RectangleShape shape;

public:
Paletka(float startX, float startY, float startSZER, float startWYS, float startPRED)
    : x(startX), y(startY), szerokosc(startSZER), wysokosc(startWYS), predkosc(startPRED)
{
    shape.setSize({szerokosc, wysokosc});
    shape.setOrigin({szerokosc/2, wysokosc/2});
    shape.setPosition({x, y});
    shape.setFillColor(sf::Color::Green);
}
    void moveLeft() {
        x-=predkosc;
        shape.setPosition({x, y});
    }
    void moveRight() {
        x+=predkosc;
        shape.setPosition({x, y});
    }
    void clampToBounds(float width){
        if(x - szerokosc/2 <= 0){
            x = szerokosc/2;
        }
        if(x + szerokosc/2 >= width){
            x = width - szerokosc/2;
        }
        shape.setPosition({x, y});
    }
    void draw(sf::RenderTarget& target){
        target.draw(shape);
    }

    float getX() const {return x;}
    float getY() const {return y;}
    float getSzerokosc() const {return szerokosc;}
    float getWysokosc() const {return wysokosc;}
};

class Pilka {
private:
float x, y;
float vx, vy;
float radius;
sf::CircleShape shape;

public:
Pilka(float startX, float startY, float startvx, float startvy, float startRadius)
    : x(startX), y(startY), vx(startvx), vy(startvy), radius(startRadius)
{
    shape.setRadius(radius);
    shape.setOrigin({radius, radius});
    shape.setPosition({x, y});
    shape.setFillColor(sf::Color::White);
}
    void move() {
        x += vx;
        y += vy;
        shape.setPosition({x, y});
    }
    void bounceX(){
        vx = -vx;
    }
    void bounceY(){
        vy = -vy;
    }
    void collideWalls(float width, float height){

        if (x-radius <= 0.f){
            x = radius;
            bounceX();
        }
        else if (x+radius>= width){
            x = width - radius;
            bounceX();
        }
        if (y- radius <= 0.f){
            y = radius;
            bounceY();
        }
        shape.setPosition({x, y});
    }

    bool collidePaddle(const Paletka& p){
        float palX = p.getX();
        float palY = p.getY();
        float palW = p.getSzerokosc();
        float palH = p.getWysokosc();

        bool nad = (x >= palX - palW/2) && (x <= palX + palW/2);
        bool dotkniecie = ((y + radius) >= (palY - palH/2)) && ((y - radius) < (palY - palH/2));

        if (nad && dotkniecie){
            vy = -std::abs(vy);
            y = (palY - palH/2) - radius;
            shape.setPosition({x, y});
            return true;
        }
        return false;
    }

    void draw(sf::RenderTarget& target){
        target.draw(shape);
    }

    float getX() const {return x;}
    float getY() const {return y;}
    float getVx() const {return vx;}
    float getVy() const {return vy;}
    float getRadius() const {return radius;}
    sf::FloatRect getBounds() const { return shape.getGlobalBounds(); }

};

class Stone : public sf::RectangleShape{

private:
    int m_punktyZycia;
    bool m_jestZniszczony;
    static const std::array<sf::Color, 4> m_colorLUT;

public:

    Stone(sf::Vector2f startPos, sf::Vector2f rozmiar, int L)
        : m_punktyZycia(L), m_jestZniszczony(false){
        this->setPosition(startPos);
        this->setSize(rozmiar);
        this->setOutlineThickness(2.f);
        aktualizujKolor();
    }
    void trafienie(){
        if (m_jestZniszczony) return;
        m_punktyZycia--;
        if (m_punktyZycia <= 0)
            m_jestZniszczony = true;
        aktualizujKolor();
    }
    void aktualizujKolor(){
        if (m_punktyZycia >= 0 && m_punktyZycia <=3)
            this->setFillColor(m_colorLUT[m_punktyZycia]);
    }

    bool isDestroyed() const { return m_jestZniszczony; }

    void draw(sf::RenderTarget& target) const{
        if (!m_jestZniszczony)
            target.draw(*this);
    }
};

const std::array<sf::Color, 4> Stone::m_colorLUT = {
    sf::Color::Transparent,
    sf::Color::Red,
    sf::Color::Yellow,
    sf::Color::Blue

};

int main(){
    int klatka = 0;
    const float WIDTH = 640.f;
    const float HEIGHT = 480.f;
   sf::RenderWindow window(sf::VideoMode({(unsigned)WIDTH, (unsigned)HEIGHT}), "Arkanoid test");
    window.setFramerateLimit(60);

    Paletka pal(320.f, 440.f, 100.f, 20.f, 8.f);
    Pilka pilka(320.f, 300.f, 4.f, 3.f, 8.f);

    const int ILOSC_KOLUMN = 6;
    const int ILOSC_WIERSZY = 7;
    const float ROZMIAR_BLOKU_Y = 25.f;
    const float ROZMIAR_BLOKU_X = (WIDTH - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;

    std::vector<Stone> bloki;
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

    while (window.isOpen()){
        while (const std::optional event = window.pollEvent()) {
             if (event->is<sf::Event::Closed>()){
                window.close();
             }
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
            pal.moveLeft();}
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
            pal.moveRight(); }
        pal.clampToBounds(WIDTH);
        pilka.move();
        pilka.collideWalls(WIDTH, HEIGHT);
        if (pilka.collidePaddle(pal)) { std::cout << "HIT PADDLE\n"; }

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

        if (pilka.getY() - pilka.getRadius() > HEIGHT) { std::cout << "MISS! KONIEC GRY\n";
        window.close();}
        window.clear(sf::Color(20, 20, 30));
        pal.draw(window);
        pilka.draw(window);
        for (auto& stone : bloki){
            stone.draw(window);
        }
        window.display();
        if(++klatka>=10){
            std::cout << "x=" << pilka.getX() << " y=" << pilka.getY()
            << " vx=" << pilka.getVx() << " vy=" << pilka.getVy() << std::endl;
            klatka = 0;
        }
    }
        return 0;
}
