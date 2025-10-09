#pragma once

#include <SFML/Graphics.hpp>
#include <iostream>


class Sanity
{
    public:
        Sanity(int x, int y) : _x(x), _y(y) {
            std::cout << "Sanity Started!" << std::endl;
        }
        
        bool isSane(int x, int y)
        {
            sf::Time elapsed = _clock.getElapsedTime();
            if (elapsed.asSeconds() >= 3 && _x == x && _y == y) {
                std::cout << "You have gone insane" << std::endl;
                return false;
            } else if  (_x != x || _y != y) {
                _x = x;
                _y = y;
                _clock.restart();
            }
            return true;
        }

    private:
        int _x;
        int _y;
        sf::Clock _clock;
};
