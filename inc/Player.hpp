#pragma once

#include <SFML/Graphics.hpp>

class Player : public sf::RectangleShape
{
public:
	void	update(sf::Vector2f const &input, float dt);

private:
	sf::Vector2f	_v{};
	sf::Vector2f	_a{};
	float			_v_max	= 500;
	float			_a_max	= 20;
	float			_drag	= 15;
};
