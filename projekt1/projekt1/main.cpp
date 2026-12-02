#include <SFML/Graphics.hpp>
#include "paletka.h"
#include "pilka.h"
#include "stone.h"


int main()
{
    const float WIDTH = 640.f;
    const float HEIGHT = 480.f;
    sf::RenderWindow window(sf::VideoMode({(unsigned)WIDTH, (unsigned)HEIGHT}), "Arkanoid test");
    window.setFramerateLimit(120); 
    paletka pal1(10.0, HEIGHT - 5, 100.0, 10.0, 10);
    pilka pil1(350.0, 300.0, 2, 2, 10);
    std::vector<Stone> bloki;
    const int ILOSC_KOLUMN = 6;
    const int ILOSC_WIERSZY = 7;
    const float ROZMIAR_BLOKU_Y = 25.f;
    const float ROZMIAR_BLOKU_X = (WIDTH - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;
for (int i = 0; i < ILOSC_WIERSZY; i++) {
    float posY = 50.f + i * (ROZMIAR_BLOKU_Y + 2.f);
    int L = (i < 1) ? 3 : (i < 3) ? 2 : 1;

    for (int j = 0; j < ILOSC_KOLUMN; j++) {
        float posX = ROZMIAR_BLOKU_X/2 + j * (ROZMIAR_BLOKU_X + 2.f);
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
        float r = pil1.getRadiusp();
        float bok = ROZMIAR_BLOKU_X/2 + r;
        float wyzej = ROZMIAR_BLOKU_Y/2  + r;
        for(int i = 0; i < bloki.size(); i++){
        if(bloki[i].isDestroyed()){
            continue;
        }
        
        
        float poz_wys = abs(pil1.getYp() - bloki[i].getPosition().y);
        float poz_bok = abs(pil1.getXp() - bloki[i].getPosition().x);
        
        
        if(poz_wys <= wyzej && poz_bok <= bok)
            {
            float wnikanieX = bok - poz_bok;
            float wnikanieY = wyzej - poz_wys;

            if (wnikanieX < wnikanieY) {
                pil1.bounceX();
                bloki[i].trafienie();
                if (bloki[i].isDestroyed()) {
                bloki.erase(bloki.begin() + i);
        }
            } else {
                pil1.bounceY();
                bloki[i].trafienie();
                if (bloki[i].isDestroyed()) {
                bloki.erase(bloki.begin() + i);
        }
            }

            break;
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