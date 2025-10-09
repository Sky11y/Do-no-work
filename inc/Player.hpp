#pragma once

#include <SFML/Graphics.hpp>
#include "Sanity.hpp"

class Map;

class Player : public sf::RectangleShape
{
public:
	void update(sf::Vector2f const &input, float dt, const Map& map);
	void setStartPosition(const Map& map);
	float getHealth() const { return _health; }
	void setHealth(float amount) { _health = amount; if (_health < 0) _health = 0;}
private:
	sf::Vector2f	_v{};
	sf::Vector2f	_a{};
	float			_v_max	= 500;
	float			_a_max	= 20;
	float			_drag	= 15;
    Sanity          _sanity{0, 0};
	float			_health = 100.0f;
};
