#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "paletka.h"
#include "pilka.h"
#include "stone.h"

class game {
private:
    static constexpr float WIDTH = 640.f;
    static constexpr float HEIGHT = 480.f;
    static constexpr int ILOSC_KOLUMN = 6;
    static constexpr int ILOSC_WIERSZY = 7;
    static constexpr float ROZMIAR_BLOKU_Y = 25.f;
    static constexpr float ROZMIAR_BLOKU_X = (WIDTH - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;

    sf::RenderWindow m_window;
    sf::Clock m_deltaClock;
    paletka m_paletka;
    pilka m_pilka;
    std::vector<Stone> m_bloki;

    void processEvents();
    void update(sf::Time dt);
    void render();

public:
    game();
    void run();
};