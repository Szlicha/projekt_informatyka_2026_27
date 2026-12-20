#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "paletka.h"
#include "pilka.h"
#include "stone.h"

struct BlockData {
 float x, y;
 int hp;
};

class gamestate{
    private:
    sf::Vector2f paddlePosition;
    sf::Vector2f ballPosition;
    sf::Vector2f ballVelocity; 
    std::vector<BlockData> blocks;
    public:
    gamestate(const paletka&, const pilka&, const std::vector<Stone>&);
    bool saveToFile(const std::string& filename);
    gamestate() = default;
    bool loadFromFile(const std::string& filename);
    void apply(paletka& p, pilka& pi, std::vector<Stone>& st, sf::Vector2f blockSize) const;
};