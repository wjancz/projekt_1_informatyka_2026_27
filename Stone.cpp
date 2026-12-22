#include "Stone.h"

const std::array<sf::Color, 4> Stone::m_colorLUT = {
    sf::Color::Transparent,
    sf::Color::Red,
    sf::Color::Yellow,
    sf::Color::Blue
};

const std::array<sf::IntRect, 4> Stone::m_rectLUT = {
    sf::IntRect({0, 0}, {0, 0}),
    sf::IntRect({16, 8}, {16, 8}),
    sf::IntRect({0, 24}, {16, 8}),
    sf::IntRect({0, 16}, {16, 8})
};

Stone::Stone(sf::Vector2f startPos, sf::Vector2f rozmiar, int L)
    : m_punktyZycia(L), m_jestZniszczony(false)
{
    this->setPosition(startPos);
    this->setSize(rozmiar);
    this->setOutlineThickness(1.f);
    this->setOutlineColor(sf::Color::Black);
    aktualizujKolor();
}

void Stone::ustawTeksture(const sf::Texture& tekstura) {
    this->setTexture(&tekstura);
    m_maTeksture = true;
    aktualizujKolor();
}

void Stone::trafienie() {
    if (m_jestZniszczony) return;
    m_punktyZycia--;
    aktualizujKolor();
    if (m_punktyZycia <= 0)
        m_jestZniszczony = true;
}

void Stone::aktualizujKolor() {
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

void Stone::draw(sf::RenderTarget& target) const {
    if (!m_jestZniszczony)
        target.draw(*this);
}