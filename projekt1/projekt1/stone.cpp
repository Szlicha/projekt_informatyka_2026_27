#include "stone.h"

Stone::Stone(sf::Vector2f startPos, sf::Vector2f rozmiar, int L){
    m_punktyZycia = L;
    m_jestZniszczony = false;
    this->setPosition(startPos);
    this->setSize(rozmiar);
    setOrigin(rozmiar / 2.f);
    setOutlineThickness(2.f);
    aktualizujKolor();
}

void Stone::trafienie(){
    if(m_jestZniszczony == true){
        return;
    }
    m_punktyZycia -= 1;
    if(m_punktyZycia < 1){
        m_jestZniszczony = true;
    }
    aktualizujKolor();

}

void Stone::aktualizujKolor(){
    if(m_punktyZycia > 0 && m_jestZniszczony == false){
        this->setFillColor(m_colorLUT[m_punktyZycia]);
    }
    
}

void Stone::draw(sf::RenderTarget &target) const {
    if(m_jestZniszczony == false){
    target.draw(*this);
    }
}

const std::array<sf::Color, 4> Stone::m_colorLUT = {//różne kolory dla różnych poziomów wytrzymałości
    sf::Color::Transparent, // L = 0
    sf::Color::Red,         // L = 1
    sf::Color::Yellow,      // L = 2
    sf::Color::Blue         // L = 3
};
bool Stone::isDestroyed(){
    return m_jestZniszczony;}

int Stone::getHP() const{
    return m_punktyZycia;
}