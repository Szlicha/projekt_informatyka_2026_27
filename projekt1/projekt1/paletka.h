#pragma once
#include <SFML/Graphics.hpp>
class paletka{
    private:
    float x;
    float y;
    float szerokosc;
    float wysokosc;
    float predkosc;
    sf::RectangleShape shape;

    public:
    paletka(float x, float y, float szerokosc, float wysokosc, float predkosc);

    void moveLeft();
    void moveRight();
    void clampToBounds(float width);
    void draw(sf::RenderTarget& target) const;
    void setPosition(float n_x, float n_y);
    float getX() const {
        return x;
    }
    float getY() const {
        return y;
    }
    float getSzerokosc(){
        return szerokosc;
    }
    float getWysokosc(){
        return wysokosc;
    }
};

