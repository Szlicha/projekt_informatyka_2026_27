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

};