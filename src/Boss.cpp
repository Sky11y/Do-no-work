#include "Boss.hpp"
#include <iostream>

Boss::Boss(float x, float y)
	: speed(200), direction(sf::Vector2f(-1.f, 0.f)), dirVector(sf::Lines, 2), pos(x, y)
{
	circle.setRadius(20.f);
	circle.setPosition(pos);
	circle.setFillColor(sf::Color::Green);
	sf::Vector2f offset = {pos.x + 20.f, pos.y + 20.f};
	dirVector[0].position = offset;
	dirVector[0].color = sf::Color::Red;
	dirVector[1].position = dirVector[0].position + direction * 50.f;
	dirVector[1].color = sf::Color::Red;
}


void Boss::draw(sf::RenderWindow& win)
{
	win.draw(circle);
	win.draw(dirVector);
}


void Boss::update(float dt)
{
	if (direction.x == -1.f) {
		if (pos.x <= 200) {
			direction.x = 0.f;
			direction.y = -1.f;
		}
	}
	else if (direction.x == 1.f) {
		if (pos.x >= 800) {
			direction.x = 0.f;
			direction.y = 1.f;
		}
	}
	else if (direction.y == -1.f) {
		if (pos.y <= 200) {
			direction.x = 1.f;
			direction.y = 0.f;
		}
	}
	else if (direction.y == 1.f) {
		if (pos.y >= 800) {
			direction.x = -1.f;
			direction.y = 0.f;
		}
	}
	pos.x += direction.x * speed * dt;
	pos.y += direction.y * speed * dt;
	sf::Vector2f offset = {pos.x + 20.f, pos.y + 20.f};
	dirVector[0].position = offset;
	dirVector[0].color = sf::Color::Red;
	dirVector[1].position = dirVector[0].position + direction * 50.f;
	dirVector[1].color = sf::Color::Red;
	circle.setPosition(pos);
}
