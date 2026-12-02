#include <SFML/Graphics.hpp>
#include "paletka.h"
#include "pilka.h"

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