#pragma once
#include <SFML/Graphics.hpp>
#include <cmath>
#include "Paletka.h"

class Pilka {
private:
    float x, y;
    float vx, vy;
    float promien;
    sf::CircleShape shape;

public:
    Pilka(float startX, float startY, float startVx, float startVy, float startPromien);

    void reset(sf::Vector2f pos, sf::Vector2f vel);

    void move();

    void bounceX();

    void bounceY();

    void collideWalls(float width, float height);
    
    bool collidePaddle(const Paletka& p);
    
    void draw(sf::RenderTarget& target);

    float getX() const { return x; }
    float getY() const { return y; }
    float getVx() const { return vx; }
    float getVy() const { return vy; }
    float getRadius() const { return promien; }
    sf::FloatRect getBounds() const { return shape.getGlobalBounds(); }
};