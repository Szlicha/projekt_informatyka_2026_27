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

int main()
{
    const float WIDTH = 640.f;
    const float HEIGHT = 480.f;
    sf::RenderWindow window(sf::VideoMode({(unsigned)WIDTH, (unsigned)HEIGHT}), "Arkanoid test");
    window.setFramerateLimit(20); 
    paletka pal1(10.0, HEIGHT - 5, 100.0, 10.0, 10);
    pilka pil1(10.0, 10.0, 5, 5, 10);
    
    while (window.isOpen())
     {
     while (const std::optional event = window.pollEvent())
         {
             if (event->is<sf::Event::Closed>())
                window.close();
         }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) { pal1.moveLeft(); } 
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) { pal1.moveRight(); } 
    pal1.clampToBounds(WIDTH); 
        pil1.move(); 
        pil1.collideWalls(WIDTH, HEIGHT); 
       if (pil1.collidePaddle(pal1)) {
        pil1.bounceY();
}
        if (pil1.getYp() - pil1.getRadiusp() > HEIGHT) {break;} 
         window.clear(sf::Color(20, 20, 30));
        pal1.draw(window);
        pil1.draw(window);
        window.display(); 
    }

    // while (window.isOpen())
    // {
    //     while (const std::optional event = window.pollEvent())
    //     {
    //         if (event->is<sf::Event::Closed>())
    //             window.close();
    //     }
    //     printf("width: %d height: %d\n",window.getSize().x, window.getSize().y);
    //     window.clear();
    //     pal1.draw(window);
    //     pil1.draw(window);
    //     window.display();
        
    // }
}