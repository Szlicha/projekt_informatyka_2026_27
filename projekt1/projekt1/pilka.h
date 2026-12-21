#pragma once
#include <SFML/Graphics.hpp>
#include "paletka.h"

class pilka{
    private:
    float x,y;
    float vx, vy;
    float radius; 
    sf::CircleShape shape;
    public:
    pilka(float x, float y, float vx, float vy, float radius);
    void move();
    void bounceX(); 
    void bounceY();
    void collideWalls(float width, float height);
    bool collidePaddle(paletka& p);
    float getXp() const {return x;};
    float getYp() const {return y;};
    float getVxp() const {return vx;};
    float getVyp() const{return vy;};
    float getRadiusp() {return radius;};
    void setPosition_pil(float pn_x, float pn_y);//obie metody setPosition_pil oraz setVelocity_pil zostały dodane na potrzeby wczytywania stanu gry
    void setVelocity_pil(float vn_x, float vn_y);
    void draw(sf::RenderTarget& target);
};

