#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "paletka.h"
#include "pilka.h"
#include "stone.h"
#include "gamestate.h"

class Game {
private:
    static constexpr float WIDTH = 800.f;
    static constexpr float HEIGHT = 600.f;
    static constexpr int ILOSC_KOLUMN = 6;
    static constexpr int ILOSC_WIERSZY = 7;
    static constexpr float ROZMIAR_BLOKU_Y = 25.f;
    static constexpr float ROZMIAR_BLOKU_X = (WIDTH - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;

    paletka m_paletka;
    pilka m_pilka;
    std::vector<Stone> m_bloki;
    bool m_gameOver = false;

public:
    Game();
    void update(sf::Time dt);
    void render(sf::RenderTarget& target);
    bool isGameOver() const { return m_gameOver; }
   gamestate parametry() const {
    return gamestate(m_paletka, m_pilka, m_bloki);
}
paletka& getPaletka() { return m_paletka; } //gettery na potrzeby metody apply w main.cpp
pilka& getPilka() { return m_pilka; }
std::vector<Stone>& getBloki() { return m_bloki; }
sf::Vector2f getBlockSize() const { return {ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y}; }
};