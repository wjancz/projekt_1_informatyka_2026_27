#pragma once
#include <SFML/Graphics.hpp>

class Pocisk {
private:
    float x, y;
    float vy;
    float rozmiar;
    bool jestZniszczony;
    sf::RectangleShape shape;

public:
    Pocisk(float startX, float startY, float startVy = -8.f, float startRozmiar = 4.f);

    void move();

    void trafienie();

    bool isDestroyed() const { return jestZniszczony; }

    void draw(sf::RenderTarget& target) const;

    float getX() const { return x; }
    float getY() const { return y; }
    float getVy() const { return vy; }
    float getRozmiar() const { return rozmiar; }
    sf::FloatRect getBounds() const { return shape.getGlobalBounds(); }
};