#include <SFML/Graphics.hpp>
#include <exception>
#include <iostream>
#include <vector>
#include "Game.h"
#include "gamestate.h"
#include "paletka.h"
#include "pilka.h"
#include "stone.h"

#define MAX_LICZBA_POZIOMOW 4

enum class GameState { Menu, Playing, Scores, Exiting };

class Menu {
private:
    sf::Font font;
    std::vector<sf::Text> menu;
    int selectedItem = 0;

public:
    Menu(float width, float height);
    ~Menu() {}
    void przesunG();
    void przesunD();
    int getSelectedItem() { return selectedItem; }
    void draw(sf::RenderWindow& window);
};

Menu::Menu(float width, float height) {
    if (!font.openFromFile("arial.ttf") &&
        !font.openFromFile("C:/Windows/Fonts/arial.ttf")) {
        std::cerr << "Nie znaleziono czcionki arial.ttf\n";
        return;
    }

    menu.reserve(MAX_LICZBA_POZIOMOW);

    sf::Text t(font);
    t.setFillColor(sf::Color::Cyan);
    t.setStyle(sf::Text::Bold);
    t.setString("Nowa gra");
    t.setPosition(sf::Vector2f(width / 3.f, height / (MAX_LICZBA_POZIOMOW + 1) * 1.f));
    menu.push_back(t);

    t.setFillColor(sf::Color::White);
    t.setStyle(sf::Text::Regular);
    t.setString("Wczytaj gre");
    t.setPosition(sf::Vector2f(width / 3.f, height / (MAX_LICZBA_POZIOMOW + 1) * 2.f));
    menu.push_back(t);

    t.setString("Ostatnie wyniki");
    t.setPosition(sf::Vector2f(width / 3.f, height / (MAX_LICZBA_POZIOMOW + 1) * 3.f));
    menu.push_back(t);

    t.setString("Wyjscie");
    t.setPosition(sf::Vector2f(width / 3.f, height / (MAX_LICZBA_POZIOMOW + 1) * 4.f));
    menu.push_back(t);
}

void Menu::draw(sf::RenderWindow& window) {
    for (size_t i = 0; i < menu.size(); i++) {
        window.draw(menu[i]);
    }
}

void Menu::przesunG() {
    if (menu.empty()) return;
    if (selectedItem >= 0 && selectedItem < MAX_LICZBA_POZIOMOW) {
        menu[selectedItem].setFillColor(sf::Color::White);
        menu[selectedItem].setStyle(sf::Text::Regular);
        selectedItem--;
        if (selectedItem < 0)
            selectedItem = MAX_LICZBA_POZIOMOW - 1;
        menu[selectedItem].setFillColor(sf::Color::Cyan);
        menu[selectedItem].setStyle(sf::Text::Bold);
    }
}

void Menu::przesunD() {
    if (menu.empty()) return;
    if (selectedItem >= 0 && selectedItem < MAX_LICZBA_POZIOMOW) {
        menu[selectedItem].setFillColor(sf::Color::White);
        menu[selectedItem].setStyle(sf::Text::Regular);
        selectedItem++;
        if (selectedItem >= MAX_LICZBA_POZIOMOW)
            selectedItem = 0;
        menu[selectedItem].setFillColor(sf::Color::Cyan);
        menu[selectedItem].setStyle(sf::Text::Bold);
    }
}

int main() {
    try {
        sf::RenderWindow window(sf::VideoMode({800, 600}), "Arkanoid");
        window.setFramerateLimit(120);

        Menu menu(static_cast<float>(window.getSize().x), static_cast<float>(window.getSize().y));
        Game game;
        GameState currentState = GameState::Menu;
        sf::Clock deltaClock;

        while (window.isOpen()) {
            sf::Time dt = deltaClock.restart();

            while (const std::optional event = window.pollEvent()) {
                if (event->is<sf::Event::Closed>()) {
                    window.close();
                }

                if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                    switch (currentState) {
                        case GameState::Menu:
                            if (keyPressed->scancode == sf::Keyboard::Scancode::Up) {
                                menu.przesunG();
                            } else if (keyPressed->scancode == sf::Keyboard::Scancode::Down) {
                                menu.przesunD();
                            } else if (keyPressed->scancode == sf::Keyboard::Scancode::Enter) {
                                if (menu.getSelectedItem() == 0) {
                                    game = Game();
                                    currentState = GameState::Playing;
                                } 
                               else if (menu.getSelectedItem() == 1) {
                                gamestate wczytanie;
                                if (wczytanie.loadFromFile("saveGame.txt")) {
                                game = Game();
                                wczytanie.apply(game.getPaletka(), game.getPilka(), game.getBloki(), game.getBlockSize());
                                currentState = GameState::Playing;
                                } else {
                                std::cerr << "Blad: nie udalo sie wczytac pliku zapisu.\n";
                                }
}
                                else if (menu.getSelectedItem() == 2) {
                                    std::cout << "Najlepsze wyniki..." << std::endl;
                                    currentState = GameState::Scores;
                                } else if (menu.getSelectedItem() == 3) {
                                    currentState = GameState::Exiting;
                                }
                            }
                            break;

                        case GameState::Playing:
                        case GameState::Scores:
                            if (keyPressed->scancode == sf::Keyboard::Scancode::Escape) {
                                currentState = GameState::Menu;
                            }
                            else if (keyPressed->scancode == sf::Keyboard::Scancode::P) {
                            gamestate stan = game.parametry();
                            stan.saveToFile("saveGame.txt");
                            }
                            break;

                        case GameState::Exiting:
                            break;
                    }
                }
            }

            if (currentState == GameState::Exiting) {
                window.close();
                break;
            }

            if (currentState == GameState::Playing) {
                game.update(dt);
                if (game.isGameOver()) {
                    currentState = GameState::Menu;
                }
            }

            window.clear(sf::Color(20, 20, 30));

            switch (currentState) {
                case GameState::Menu:
                    menu.draw(window);
                    break;
                case GameState::Playing:
                    game.render(window);
                    break;
                case GameState::Scores:
                case GameState::Exiting:
                    break;
            }

            window.display();
        }
    } catch (const std::exception& e) {
        std::cerr << "Wyjatek: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}