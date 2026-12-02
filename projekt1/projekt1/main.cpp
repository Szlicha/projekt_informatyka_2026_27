#include <SFML/Graphics.hpp>
#include "paletka.h"
#include "pilka.h"
#include "stone.h"


int main()
{
    const float WIDTH = 640.f;
    const float HEIGHT = 480.f;
    sf::RenderWindow window(sf::VideoMode({(unsigned)WIDTH, (unsigned)HEIGHT}), "Arkanoid test");
    window.setFramerateLimit(60); 
    paletka pal1(10.0, HEIGHT - 5, 100.0, 10.0, 10);
    pilka pil1(350.0, 200.0, 2, 2, 10);
    std::vector<Stone> bloki;
    const int ILOSC_KOLUMN = 6;
    const int ILOSC_WIERSZY = 7;
    const float ROZMIAR_BLOKU_Y = 25.f;
    const float ROZMIAR_BLOKU_X = (WIDTH - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;
for (int i = 0; i < ILOSC_WIERSZY; i++) {
    float posY = 50.f + i * (ROZMIAR_BLOKU_Y + 2.f);
    int L = (i < 1) ? 3 : (i < 3) ? 2 : 1;

    for (int j = 0; j < ILOSC_KOLUMN; j++) {
        float posX = j * (ROZMIAR_BLOKU_X + 2.f);
        bloki.emplace_back(
            sf::Vector2f(posX, posY),
            sf::Vector2f(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y),
            L
        );
    }
}
    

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
        for(int i = 0; i < bloki.size(); i++){
        if(bloki[i].isDestroyed()){
            continue;
        }
        if(pil1.getYp() + pil1.getRadiusp() > bloki[i].getPosition().y + ROZMIAR_BLOKU_Y/2 || pil1.getYp() + pil1.getRadiusp() < bloki[i].getPosition().y + ROZMIAR_BLOKU_Y/2 || pil1.getXp() + pil1.getRadiusp() > bloki[i].getPosition().x + ROZMIAR_BLOKU_X/2 || pil1.getXp() + pil1.getRadiusp() < bloki[i].getPosition().x + ROZMIAR_BLOKU_X/2){
            bloki[i].trafienie();
            if()
            
        }
        
        }
        if (pil1.getYp() - pil1.getRadiusp() > HEIGHT) {break;} 
         window.clear(sf::Color(20, 20, 30));
        pal1.draw(window);
        pil1.draw(window);
        for(int i = 0; i < bloki.size(); i++){
            window.draw(bloki[i]);
        }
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