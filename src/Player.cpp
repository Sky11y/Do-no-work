#include "Player.hpp"
#include "Map.hpp"
#include <cmath>

#define EPSILON		0.0001f
#define PLAYERSIZE 75.0f

static float	vec_len(sf::Vector2f const &vec)
{
	return (std::sqrt(vec.x * vec.x + vec.y * vec.y));
}

void Player::setStartPosition(const Map& map) {
    sf::Vector2f tileCenter = map.getStartPosition();
    sf::Vector2f playerSize = getSize();

    sf::Vector2f centeredPosition = sf::Vector2f(
        tileCenter.x - (playerSize.x / 2.0f),
        tileCenter.y - (playerSize.y / 2.0f)
    );
    
    setPosition(centeredPosition);
    _v = sf::Vector2f(0, 0);
}


void Player::update(sf::Vector2f const &input, float dt, const Map& map)
{
	float	v_scale = 0;
	float	a_scale = 0;

	if (!_sanity.isSane(static_cast<int>(getPosition().x), static_cast<int>(getPosition().y))) {
		setFillColor(sf::Color::Red);
		setHealth(getHealth() - 5.0f * dt);
		if (getHealth() <= 0) setHealth(0);
	} else {
		setFillColor(sf::Color::Yellow);
	}

	if (input.x || input.y)
		_a = input * _a_max;		// Accelerate in the input direction
	else
	{
		_a = -_v * _drag;			// Deceleration is proportional and opposite to velocity
		v_scale = vec_len(_v);
		a_scale = vec_len(_a);
		if (a_scale * dt > v_scale)	// Cap deceleration to 99 % of velocity if the drag coefficient is busted
			_a *= (1.0f / a_scale * v_scale * 0.99f / dt);
	}
	_v += _a * dt;	// Change of velocity is time times acceleration
	v_scale = vec_len(_v);
	if (v_scale > 1)			// Normalized velocity [0 - 1]
		_v *= 1.0f / v_scale;
	if (v_scale < EPSILON)		// Stop if slow enough
		_v *= 0.0f;

	float input_scale = vec_len(input);
	if (input_scale > 1)
		input_scale = 1;
	
	sf::Vector2f movement = sf::Vector2f(_v.x * _v_max * dt, _v.y * _v_max * dt);
	sf::Vector2f newPosition = getPosition() + movement;
	
	if (map.canMoveTo(newPosition, getSize())) {
		setPosition(newPosition);
	} else {
		_v = sf::Vector2f(0, 0);
	}
}
