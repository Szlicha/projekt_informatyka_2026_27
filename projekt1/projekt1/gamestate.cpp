#include <SFML/Graphics.hpp>
#include "game.h"
#include "gamestate.h"
#include <fstream>
#include <iostream>

gamestate::gamestate(const paletka& p, const pilka& pi, const std::vector<Stone>& st){
   paddlePosition = {p.getX(), p.getY()};
   ballPosition = {pi.getXp(), pi.getYp()};
   ballVelocity = {pi.getVxp(), pi.getVyp()};
   for (size_t i = 0; i < st.size(); i++) {
    blocks.push_back({ st[i].getPosition().x, st[i].getPosition().y, st[i].getHP() });
    }
};

bool gamestate::saveToFile(const std::string& filename){
std::ofstream file(filename);
if (!file.is_open()) return false;
// Zapis Paletki
file << "PALETKA " << paddlePosition.x << " " << paddlePosition.y << "\n";
// Zapis Piłki 
file << "PILKA " << ballPosition.x << " " << ballPosition.y << " "
 << ballVelocity.x << " " << ballVelocity.y << "\n";
// Zapis liczby bloków
file << "BLOKI " << blocks.size() << "\n";
// Zapis bloków
for (const auto& block : blocks) {
 file << block.x << " " << block.y << " " << block.hp << "\n";
}
file.close();
std::cout << "Zapisano stan gry do pliku: " << filename << "\n";
return true;
}

bool gamestate::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) return false;

    std::string label;
    if (!(file >> label >> paddlePosition.x >> paddlePosition.y)) return false;
    if (!(file >> label >> ballPosition.x >> ballPosition.y >> ballVelocity.x >> ballVelocity.y)) return false;

    int blocksCount;
    if (!(file >> label >> blocksCount)) return false;

    blocks.clear();
    for (int i = 0; i < blocksCount; ++i) {
        float x, y;
        int hp;
        if (!(file >> x >> y >> hp)) return false;
        blocks.push_back({x, y, hp});
    }

    file.close();
    return true;
}

void gamestate::apply(paletka& p, pilka& pi, std::vector<Stone>& st, sf::Vector2f blockSize) const {//ustawienie odczytanych parametrów dla rzeczywistych obiektów
    p.setPosition(paddlePosition.x, paddlePosition.y);
    pi.setPosition_pil(ballPosition.x, ballPosition.y);
    pi.setVelocity_pil(ballVelocity.x, ballVelocity.y);

    st.clear();
    for (const auto& block : blocks) {
        st.emplace_back(sf::Vector2f(block.x, block.y), blockSize, block.hp);
    }
}
