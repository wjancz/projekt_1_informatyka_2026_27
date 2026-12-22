#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include <cmath>
#include <optional>
#include <array>
#include <vector>
#include <algorithm>
#include "Paletka.h"
#include "Pilka.h"
#include "Pocisk.h"
#include "Stone.h"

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
