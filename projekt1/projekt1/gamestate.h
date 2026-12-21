#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "paletka.h"
#include "pilka.h"
#include "stone.h"

struct BlockData {//struktura opisująca własności bloku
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
    gamestate(const paletka&, const pilka&, const std::vector<Stone>&);//konstruktor
    bool saveToFile(const std::string& filename);//funkcja zapisująca stan gry
    gamestate() = default;
    bool loadFromFile(const std::string& filename);//funkcja wczytująca stan gry
    void apply(paletka& p, pilka& pi, std::vector<Stone>& st, sf::Vector2f blockSize) const;//funkcja ustawiająca pobrane parametry z pliku dla rzeczywistych obiektów
};