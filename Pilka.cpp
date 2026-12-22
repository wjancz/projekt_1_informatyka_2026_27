#include "Pilka.h"

Pilka::Pilka(float startX, float startY, float startVx, float startVy, float startPromien)
    : x(startX), y(startY), vx(startVx), vy(startVy), promien(startPromien)
{
    shape.setRadius(promien);
    shape.setOrigin({promien, promien});
    shape.setPosition({x, y});
    shape.setFillColor(sf::Color::White);
}

void Pilka::reset(sf::Vector2f pos, sf::Vector2f vel) {
    x = pos.x;
    y = pos.y;
    vx = vel.x;
    vy = vel.y;
    shape.setPosition({x, y});
}

void Pilka::move() {
    x += vx;
    y += vy;
    shape.setPosition({x, y});
}

void Pilka::bounceX() {
    vx = -vx;
}

void Pilka::bounceY() {
    vy = -vy;
}

void Pilka::collideWalls(float width, float height) {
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

bool Pilka::collidePaddle(const Paletka& p) {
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

void Pilka::draw(sf::RenderTarget& target) {
    target.draw(shape);
}