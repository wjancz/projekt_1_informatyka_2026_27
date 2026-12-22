#pragma once
#include <SFML/Graphics.hpp>
#include <array>

class Stone : public sf::RectangleShape {
private:
    int m_punktyZycia;
    bool m_jestZniszczony;
    bool m_maTeksture = false;
    static const std::array<sf::Color, 4> m_colorLUT;
    static const std::array<sf::IntRect, 4> m_rectLUT;

public:
    Stone(sf::Vector2f startPos, sf::Vector2f rozmiar, int L);

    void ustawTeksture(const sf::Texture& tekstura);

    void trafienie();

    void aktualizujKolor();

    bool isDestroyed() const { return m_jestZniszczony; }
    int getHP() const { return m_punktyZycia; }

    void draw(sf::RenderTarget& target) const;
};