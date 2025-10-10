#pragma once

#include <SFML/Graphics.hpp>
#include "Sanity.hpp"

// Forward declaration to avoid circular includes
class Map;

class Player
{
public:
	Player();
	Player(float x, float y);

	void update(sf::Vector2f const &input, float dt, const Map& map);
	void draw(sf::RenderWindow &win) const;
	void setStartPosition(const Map& map);
	sf::Vector2f const &getPosition();
	void setPosition(sf::Vector2f const &pos);
	float getHealth() const { return _health; }
	void setHealth(float amount) { _health = amount; if (_health < 0) _health = 0;}
	void setSpeed(float speed) { _v_max = speed; }

private:
	sf::Texture		_tex;
	sf::Sprite		_sprite;
	sf::CircleShape	_collider;
	sf::Vector2f	_v{};
	sf::Vector2f	_a{};
	float			_v_max	= 500;
	float			_a_max	= 20;
	float			_drag	= 15;
	float			_health = 100.0f;
	
	Sanity          _sanity{0, 0};
};
