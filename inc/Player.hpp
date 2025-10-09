#pragma once

#include <SFML/Graphics.hpp>
#include "Sanity.hpp"

// Forward declaration to avoid circular includes
class Map;

class Player : public sf::RectangleShape
{
public:
	void update(sf::Vector2f const &input, float dt, const Map& map);
	void setStartPosition(const Map& map);

private:
	sf::Vector2f	_v{};
	sf::Vector2f	_a{};
	float			_v_max	= 500;
	float			_a_max	= 20;
	float			_drag	= 15;
    Sanity          _sanity{0, 0};
};
