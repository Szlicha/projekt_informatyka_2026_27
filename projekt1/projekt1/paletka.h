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
    float getX() {
        return x;
    }
    float getY(){
        return y;
    }
    float getSzerokosc(){
        return szerokosc;
    }
    float getWysokosc(){
        return wysokosc;
    }
};

