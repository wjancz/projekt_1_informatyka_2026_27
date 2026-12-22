#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <fstream>
#include <string>
#include "Game.h"

struct BlockData
{
    float x, y;
    int hp;
};

class Gamestate
{
private:
    sf::Vector2f paddlePosition;
    sf::Vector2f ballPosition;
    sf::Vector2f ballVelocity;
    int score = 0;
    std::vector<BlockData> blocks;

public:
    Gamestate() = default;

    void capture(const Paletka& paletka, const Pilka& pilka, int wynik, const std::vector<Stone>& bloki)
    {
        paddlePosition = {paletka.getX(), paletka.getY()};
        ballPosition = {pilka.getX(), pilka.getY()};
        ballVelocity = {pilka.getVx(), pilka.getVy()};
        score = wynik;

        blocks.clear();
        blocks.reserve(bloki.size());

        for (const auto& stone : bloki)
        {
            if (!stone.isDestroyed())
            {
                blocks.push_back({stone.getPosition().x, stone.getPosition().y, stone.getHP()});
            }
        }
    }

    bool saveToFile(const std::string& filename)
    {
        std::ofstream file(filename);
        if (!file.is_open())
        {
            return false;
        }

        file << "PADDLE " << paddlePosition.x << " " << paddlePosition.y << "\n";
        file << "BALL " << ballPosition.x << " " << ballPosition.y << " "
             << ballVelocity.x << " " << ballVelocity.y << "\n";
        file << "SCORE " << score << "\n";
        file << "BLOCKS_COUNT " << blocks.size() << "\n";

        for (const auto& block : blocks)
        {
            file << block.x << " " << block.y << " " << block.hp << "\n";
        }

        file.close();
        return true;
    }

    bool loadFromFile(const std::string& filename)
    {
        std::ifstream file(filename);
        if (!file.is_open())
        {
            return false;
        }

        std::string label;

        if (!(file >> label >> paddlePosition.x >> paddlePosition.y))
        {
            return false;
        }

        if (!(file >> label >> ballPosition.x >> ballPosition.y >> ballVelocity.x >> ballVelocity.y))
        {
            return false;
        }

        if (!(file >> label >> score))
        {
            return false;
        }

        int blocksCount = 0;
        if (!(file >> label >> blocksCount) || blocksCount < 0)
        {
            return false;
        }

        blocks.clear();
        blocks.reserve(blocksCount);

        for (int i = 0; i < blocksCount; ++i)
        {
            float x, y;
            int hp;
            if (!(file >> x >> y >> hp) || hp < 1 || hp > 3)
            {
                blocks.clear();
                return false;
            }
            blocks.push_back({x, y, hp});
        }

        file.close();
        return true;
    }

    void apply(Game& game)
    {
        game.getPaletka().setPosition(paddlePosition);
        game.getPilka().reset(ballPosition, ballVelocity);
        game.setWynik(score);
        game.getPociski().clear();

        auto& stones = game.getBloki();
        stones.clear();
        const float ROZMIAR_BLOKU_X = (800.f - (8 - 1) * 2.f) / 8.f;
        sf::Vector2f size(ROZMIAR_BLOKU_X, 25.f);
        stones.reserve(blocks.size());

        for (const auto& data : blocks)
        {
            stones.emplace_back(sf::Vector2f(data.x, data.y), size, data.hp);
        }

        game.ustawTeksture();
    }
};
