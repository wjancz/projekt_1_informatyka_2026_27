#pragma once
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
    Paletka(float startX, float startY, float startSzerokosc, float startWysokosc, float startPredkosc)
        : x(startX), y(startY), szerokosc(startSzerokosc), wysokosc(startWysokosc), predkosc(startPredkosc)
    {
        shape.setSize({szerokosc, wysokosc});
        shape.setOrigin({szerokosc / 2.f, wysokosc / 2.f});
        shape.setPosition({x, y});
        shape.setFillColor(sf::Color::Green);
    }

    void ustawTeksture(const sf::Texture& tekstura) {
        shape.setTexture(&tekstura);
        shape.setTextureRect(sf::IntRect({32, 0}, {32, 8}));
        shape.setFillColor(sf::Color::White);
    }

    void setPosition(sf::Vector2f pos) {
        x = pos.x;
        y = pos.y;
        shape.setPosition({x, y});
    }

    void moveLeft() {
        x -= predkosc;
        shape.setPosition({x, y});
    }

    void moveRight() {
        x += predkosc;
        shape.setPosition({x, y});
    }

    void clampToBounds(float width) {
        if (x - szerokosc / 2.f <= 0.f) {
            x = szerokosc / 2.f;
        }
        if (x + szerokosc / 2.f >= width) {
            x = width - szerokosc / 2.f;
        }
        shape.setPosition({x, y});
    }

    void draw(sf::RenderTarget& target) {
        target.draw(shape);
    }

    float getX() const { return x; }
    float getY() const { return y; }
    float getSzerokosc() const { return szerokosc; }
    float getWysokosc() const { return wysokosc; }
};

class Pilka {
private:
    float x, y;
    float vx, vy;
    float promien;
    sf::CircleShape shape;

public:
    Pilka(float startX, float startY, float startVx, float startVy, float startPromien)
        : x(startX), y(startY), vx(startVx), vy(startVy), promien(startPromien)
    {
        shape.setRadius(promien);
        shape.setOrigin({promien, promien});
        shape.setPosition({x, y});
        shape.setFillColor(sf::Color::White);
    }

    void reset(sf::Vector2f pos, sf::Vector2f vel) {
        x = pos.x;
        y = pos.y;
        vx = vel.x;
        vy = vel.y;
        shape.setPosition({x, y});
    }

    void move() {
        x += vx;
        y += vy;
        shape.setPosition({x, y});
    }

    void bounceX() {
        vx = -vx;
    }

    void bounceY() {
        vy = -vy;
    }

    void collideWalls(float width, float height) {
        if (x - promien <= 0.f) {
            x = promien;
            bounceX();
        } else if (x + promien >= width) {
            x = width - promien;
            bounceX();
        }
        if (y - promien <= 0.f) {
            y = promien;
            bounceY();
        }
        shape.setPosition({x, y});
    }

    bool collidePaddle(const Paletka& p) {
        float palX = p.getX();
        float palY = p.getY();
        float palW = p.getSzerokosc();
        float palH = p.getWysokosc();

        bool nad = (x >= palX - palW / 2.f) && (x <= palX + palW / 2.f);
        bool dotkniecie = ((y + promien) >= (palY - palH / 2.f)) && ((y - promien) < (palY - palH / 2.f));

        if (nad && dotkniecie) {
            vy = -std::abs(vy);
            y = (palY - palH / 2.f) - promien;
            shape.setPosition({x, y});
            return true;
        }
        return false;
    }

    void draw(sf::RenderTarget& target) {
        target.draw(shape);
    }

    float getX() const { return x; }
    float getY() const { return y; }
    float getVx() const { return vx; }
    float getVy() const { return vy; }
    float getRadius() const { return promien; }
    sf::FloatRect getBounds() const { return shape.getGlobalBounds(); }
};

class Pocisk {
private:
    float x, y;
    float vy;
    float rozmiar;
    bool jestZniszczony;
    sf::RectangleShape shape;

public:
    Pocisk(float startX, float startY, float startVy = -8.f, float startRozmiar = 4.f)
        : x(startX), y(startY), vy(startVy), rozmiar(startRozmiar), jestZniszczony(false)
    {
        shape.setSize({rozmiar, rozmiar});
        shape.setOrigin({rozmiar / 2.f, rozmiar / 2.f});
        shape.setPosition({x, y});
        shape.setFillColor(sf::Color::Yellow);
    }

    void move() {
        y += vy;
        shape.setPosition({x, y});
    }

    void trafienie() {
        jestZniszczony = true;
    }

    bool isDestroyed() const { return jestZniszczony; }

    void draw(sf::RenderTarget& target) const {
        if (!jestZniszczony)
            target.draw(shape);
    }

    float getX() const { return x; }
    float getY() const { return y; }
    float getVy() const { return vy; }
    float getRozmiar() const { return rozmiar; }
    sf::FloatRect getBounds() const { return shape.getGlobalBounds(); }
};

class Stone : public sf::RectangleShape {
private:
    int m_punktyZycia;
    bool m_jestZniszczony;
    bool m_maTeksture = false;
    static const std::array<sf::Color, 4> m_colorLUT;
    static const std::array<sf::IntRect, 4> m_rectLUT;

public:
    Stone(sf::Vector2f startPos, sf::Vector2f rozmiar, int L)
        : m_punktyZycia(L), m_jestZniszczony(false)
    {
        this->setPosition(startPos);
        this->setSize(rozmiar);
        this->setOutlineThickness(1.f);
        this->setOutlineColor(sf::Color::Black);
        aktualizujKolor();
    }

    void ustawTeksture(const sf::Texture& tekstura) {
        this->setTexture(&tekstura);
        m_maTeksture = true;
        aktualizujKolor();
    }

    void trafienie() {
        if (m_jestZniszczony) return;
        m_punktyZycia--;
        aktualizujKolor();
        if (m_punktyZycia <= 0)
            m_jestZniszczony = true;
    }

    void aktualizujKolor() {
        if (m_punktyZycia >= 1 && m_punktyZycia <= 3) {
            if (m_maTeksture) {
                this->setTextureRect(m_rectLUT[m_punktyZycia]);
                this->setFillColor(sf::Color::White);
            } else {
                this->setFillColor(m_colorLUT[m_punktyZycia]);
            }
        } else if (m_punktyZycia == 0) {
            this->setFillColor(m_colorLUT[0]);
        }
    }

    bool isDestroyed() const { return m_jestZniszczony; }
    int getHP() const { return m_punktyZycia; }

    void draw(sf::RenderTarget& target) const {
        if (!m_jestZniszczony)
            target.draw(*this);
    }
};

class Game {
private:
    const float WIDTH = 800.f;
    const float HEIGHT = 600.f;
    bool koniecGry = false;
    bool wygrana = false;
    int wynik = 0;
    float czasPrzeladowania = 0.f;

    sf::Texture teksturaPaletki;
    sf::Texture teksturaBlokow;
    bool czyTeksturaBlokow = false;

    Paletka paletka;
    Pilka pilka;
    std::vector<Pocisk> pociski;
    std::vector<Stone> bloki;

public:
    Game();
    void reset(bool tworzBloki = true);
    void ustawTeksture();
    void update(sf::Time dt);
    void render(sf::RenderTarget& target);

    bool isKoniecGry() const { return koniecGry; }
    bool isWygrana() const { return wygrana; }
    int getWynik() const { return wynik; }
    void setWynik(int nowyWynik) { wynik = nowyWynik; }

    Paletka& getPaletka() { return paletka; }
    Pilka& getPilka() { return pilka; }
    std::vector<Pocisk>& getPociski() { return pociski; }
    std::vector<Stone>& getBloki() { return bloki; }
};
