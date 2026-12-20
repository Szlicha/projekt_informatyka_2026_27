#include "paletka.h"

paletka::paletka(float px,float py,float pszerokosc, float pwysokosc, float ppredkosc){
    szerokosc = pszerokosc;
    wysokosc = pwysokosc;
    x = px;
    y = py;
    predkosc = ppredkosc;
    shape.setSize({pszerokosc, pwysokosc});
    shape.setOrigin({pszerokosc/2, pwysokosc/2});
    shape.setPosition({px, py});
    shape.setFillColor(sf::Color::Red);
}

void paletka::moveLeft(){
    x = x - predkosc;
    shape.setPosition({x, y});
}

void paletka::moveRight(){
    x = x + predkosc;
    shape.setPosition({x, y});
}

void paletka::clampToBounds(float width) {
    if (x - szerokosc / 2 < 0) {
        x = szerokosc / 2;
    }
    if (x + szerokosc / 2 > width) {
        x = width - szerokosc / 2;
    }
    shape.setPosition({x, y});
}

void paletka::draw(sf::RenderTarget& target) const{
    target.draw(shape);
}

void paletka::setPosition(float n_x, float n_y){
    x = n_x;
    y = n_y;
}