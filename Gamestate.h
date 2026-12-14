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
    std::vector<BlockData> blocks;

public:
    Gamestate() = default;

    void capture(const Paletka& paletka, const Pilka& pilka, const std::vector<Stone>& bloki)
    {
        paddlePosition = {paletka.getX(), paletka.getY()};
        ballPosition = {pilka.getX(), pilka.getY()};
        ballVelocity = {pilka.getVx(), pilka.getVy()};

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

        int blocksCount = 0;
        if (!(file >> label >> blocksCount))
        {
            return false;
        }

        blocks.clear();
        blocks.reserve(blocksCount);

        for (int i = 0; i < blocksCount; ++i)
        {
            float x, y;
            int hp;
            file >> x >> y >> hp;
            blocks.push_back({x, y, hp});
        }

        file.close();
        return true;
    }

    void apply(Paletka& p, Pilka& b, std::vector<Stone>& stones)
    {
        p.setPosition(paddlePosition);
        b.reset(ballPosition, ballVelocity);

        stones.clear();
        sf::Vector2f size((800.f - (6 - 1) * 2.f) / 6, 25.f);
        stones.reserve(blocks.size());

        for (const auto& data : blocks)
        {
            stones.emplace_back(sf::Vector2f(data.x, data.y), size, data.hp);
        }
    }
};