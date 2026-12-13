#include "game.h"
#include <cmath>

game::game()
    : m_window(sf::VideoMode({static_cast<unsigned>(WIDTH), static_cast<unsigned>(HEIGHT)}), "Arkanoid test"),
      m_paletka(10.0f, HEIGHT - 5.f, 100.0f, 10.0f, 10.0f),
      m_pilka(350.0f, 300.0f, 2.0f, 2.0f, 10.0f) 
{
    m_window.setFramerateLimit(60);

    for (int i = 0; i < ILOSC_WIERSZY; i++) {
        float posY = 50.f + i * (ROZMIAR_BLOKU_Y + 2.f);
        int L = (i < 1) ? 3 : (i < 3) ? 2 : 1;

        for (int j = 0; j < ILOSC_KOLUMN; j++) {
            float posX = ROZMIAR_BLOKU_X / 2.f + j * (ROZMIAR_BLOKU_X + 2.f);
            m_bloki.emplace_back(
                sf::Vector2f(posX, posY),
                sf::Vector2f(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y),
                L
            );
        }
    }
}

void game::run() {
    while (m_window.isOpen()) {
        sf::Time dt = m_deltaClock.restart();
        processEvents();
        update(dt);
        render();
    }
}

void game::processEvents() {
    while (const std::optional event = m_window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            m_window.close();
        }
    }
}

void game::update(sf::Time dt) {
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
        m_paletka.moveLeft();
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
        m_paletka.moveRight();
    }

    m_paletka.clampToBounds(WIDTH);
    m_pilka.move();
    m_pilka.collideWalls(WIDTH, HEIGHT);

    if (m_pilka.collidePaddle(m_paletka)) {
        m_pilka.bounceY();
    }

    if (m_pilka.getYp() - m_pilka.getRadiusp() > HEIGHT) {
        m_window.close();
        return;
    }

    float r = m_pilka.getRadiusp();
    float bok = ROZMIAR_BLOKU_X / 2.f + r;
    float wyzej = ROZMIAR_BLOKU_Y / 2.f + r;

    for (size_t i = 0; i < m_bloki.size(); i++) {
        if (m_bloki[i].isDestroyed()) {
            continue;
        }

        float poz_wys = std::abs(m_pilka.getYp() - m_bloki[i].getPosition().y);
        float poz_bok = std::abs(m_pilka.getXp() - m_bloki[i].getPosition().x);

        if (poz_wys <= wyzej && poz_bok <= bok) {
            float wnikanieX = bok - poz_bok;
            float wnikanieY = wyzej - poz_wys;

            if (wnikanieX < wnikanieY) {
                m_pilka.bounceX();
            } else {
                m_pilka.bounceY();
            }

            m_bloki[i].trafienie();
            if (m_bloki[i].isDestroyed()) {
                m_bloki.erase(m_bloki.begin() + i);
            }
            break;
        }
    }
}

void game::render() {
    m_window.clear(sf::Color(20, 20, 30));
    m_paletka.draw(m_window);
    m_pilka.draw(m_window);
    for (size_t i = 0; i < m_bloki.size(); i++) {
        m_window.draw(m_bloki[i]);
    }
    m_window.display();
}