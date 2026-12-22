#include "Pocisk.h"

Pocisk::Pocisk(float startX, float startY, float startVy, float startRozmiar)
    : x(startX), y(startY), vy(startVy), rozmiar(startRozmiar), jestZniszczony(false)
{
    shape.setSize({rozmiar, rozmiar});
    shape.setOrigin({rozmiar / 2.f, rozmiar / 2.f});
    shape.setPosition({x, y});
    shape.setFillColor(sf::Color::Yellow);
}

void Pocisk::move() {
    y += vy;
    shape.setPosition({x, y});
}

void Pocisk::trafienie() {
    jestZniszczony = true;
}

void Pocisk::draw(sf::RenderTarget& target) const {
    if (!jestZniszczony)
        target.draw(shape);
}