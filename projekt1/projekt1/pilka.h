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
    float getXp() {return x;};
    float getYp() {return y;};
    float getVxp() {return vx;};
    float getVyp() {return vy;};
    float getRadiusp() {return radius;};
    void draw(sf::RenderTarget& target);
};

pilka::pilka(float px, float py, float pvx, float pvy, float pradius){
    x = px;
    y = py;
    vx = pvx;
    vy = pvy;
    radius = pradius;
    shape.setRadius(radius);
    shape.setOrigin({radius, radius}); // żeby (x,y) było środkiem
    shape.setPosition({x, y});
    shape.setFillColor(sf::Color::White);
}

void pilka::move(){
    x += vx;
    y += vy;
    shape.setPosition({x, y});
}

void pilka::bounceX(){
    vx = -vx;
}

void pilka::bounceY(){
    vy = -vy;
}

void pilka::collideWalls(float width, float height){
    if(x - radius <= 0 || x + radius >= width){
        pilka::bounceX();
    }
    if(y - radius <= 0){
        pilka::bounceY();
    }
}

bool pilka::collidePaddle(paletka& p) {
    float pLeft   = p.getX() - p.getSzerokosc() / 2;
    float pRight  = p.getX() + p.getSzerokosc() / 2;
    float pTop    = p.getY() - p.getWysokosc() / 2;
    float pBottom = p.getY() + p.getWysokosc() / 2;

    if (vy > 0 &&
        x + radius >= pLeft && x - radius <= pRight &&
        y + radius >= pTop  && y - radius <= pBottom) {
        y = pTop - radius; // wypycha piłkę nad paletkę, żeby się nie zaklinowała
        return true;
    }
    return false;
}


void pilka::draw(sf::RenderTarget& target){
    target.draw(shape);

}