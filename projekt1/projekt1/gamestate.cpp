#include <SFML/Graphics.hpp>
#include "game.h"
#include "gamestate.h"

gamestate::gamestate(const paletka& p, const pilka& pi, const std::vector<Stone>& st){
   paddlePosition = {p.getX(), p.getY()};
   ballPosition = {pi.getXp(), pi.getYp()};
   ballVelocity = {pi.getVxp(), pi.getVyp()};
   for (size_t i = 0; i < st.size(); i++) {
    blocks.push_back({ st[i].getPosition().x, st[i].getPosition().y, st[i].getHP() });
    }
};