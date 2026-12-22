#include <cassert>
#include <iostream>
#include "Pilka.h"
#include "Paletka.h"
#include "Pocisk.h"
#include "Stone.h"

int main()
{
    Pilka pilka(400.f, 300.f, 10.f, 5.f, 10.f);

    pilka.move();
    assert(pilka.getX() == 410.f && pilka.getY() == 305.f);
    assert(pilka.getVx() == 10.f && pilka.getVy() == 5.f);
    std::cout << "[TEST ZALICZONY] Pilka - ruch podstawowy" << std::endl;

    pilka.reset({785.f, 300.f}, {10.f, 5.f});
    pilka.move();
    pilka.collideWalls(800.f, 600.f);
    assert(pilka.getVx() == -10.f);
    assert(pilka.getX() == 790.f);
    std::cout << "[TEST ZALICZONY] Pilka - odbicie prawa sciana" << std::endl;

    pilka.reset({15.f, 300.f}, {-10.f, 5.f});
    pilka.move();
    pilka.collideWalls(800.f, 600.f);
    assert(pilka.getVx() == 10.f);
    assert(pilka.getX() == 10.f);
    std::cout << "[TEST ZALICZONY] Pilka - odbicie lewa sciana" << std::endl;

    pilka.reset({400.f, 12.f}, {10.f, -5.f});
    pilka.move();
    pilka.collideWalls(800.f, 600.f);
    assert(pilka.getVy() == 5.f);
    assert(pilka.getY() == 10.f);
    std::cout << "[TEST ZALICZONY] Pilka - odbicie gorna sciana" << std::endl;


    Paletka paletka(400.f, 540.f, 100.f, 20.f, 8.f);

    paletka.moveRight();
    assert(paletka.getX() == 408.f);
    paletka.moveLeft();
    assert(paletka.getX() == 400.f);
    std::cout << "[TEST ZALICZONY] Paletka - ruch podstawowy" << std::endl;

    paletka.setPosition({400.f, 540.f});
    pilka.reset({400.f, 525.f}, {10.f, 5.f});
    assert(pilka.collidePaddle(paletka) == true);
    assert(pilka.getVy() == -5.f);
    assert(pilka.getY() == 520.f);
    std::cout << "[TEST ZALICZONY] Paletka - odbicie pilki" << std::endl;


    Stone blok({0.f, 0.f}, {100.f, 25.f}, 3);
    assert(blok.getHP() == 3 && !blok.isDestroyed());
    blok.trafienie();
    assert(blok.getHP() == 2 && !blok.isDestroyed());
    blok.trafienie();
    assert(blok.getHP() == 1 && !blok.isDestroyed());
    blok.trafienie();
    assert(blok.getHP() == 0 && blok.isDestroyed());
    std::cout << "[TEST ZALICZONY] Blok - trafienia i zniszczenie" << std::endl;


    Pocisk pocisk(100.f, 500.f, -8.f, 4.f);
    pocisk.move();
    assert(pocisk.getX() == 100.f && pocisk.getY() == 492.f);
    assert(!pocisk.isDestroyed());
    std::cout << "[TEST ZALICZONY] Pocisk - ruch podstawowy" << std::endl;

    pocisk.trafienie();
    assert(pocisk.isDestroyed());
    std::cout << "[TEST ZALICZONY] Pocisk - trafienie w blok" << std::endl;

    std::cout << "Wszystkie testy zaliczone!" << std::endl;
    return 0;
}
