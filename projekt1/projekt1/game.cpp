#include "Game.h"
#include "gamestate.h"
#include <cmath>

Game::Game()
    : m_paletka(350.f, HEIGHT - 20.f, 100.f, 10.f, 10.f),
      m_pilka(400.f, 300.f, 2.f, 2.f, 10.f)
{
    m_bloki.reserve(ILOSC_WIERSZY * ILOSC_KOLUMN);//zajęcie miejsca dla konkretnej ilości bloczków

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

void Game::update(sf::Time dt) {//sterowanie paletką w lewo oraz prawo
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
        m_gameOver = true;
        return;
    }

    float r = m_pilka.getRadiusp();
    float bok = ROZMIAR_BLOKU_X / 2.f + r;
    float wyzej = ROZMIAR_BLOKU_Y / 2.f + r;

    for (size_t i = 0; i < m_bloki.size(); i++) {
        if (m_bloki[i].isDestroyed()) {
            continue;
        }
        //obsługa kolizji między piłką, a blokami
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
//pętla dla wyświetlania bloków
void Game::render(sf::RenderTarget& target) {
    m_paletka.draw(target);
    m_pilka.draw(target);
    for (size_t i = 0; i < m_bloki.size(); i++) {
        target.draw(m_bloki[i]);
    }
}

