#include "test.hpp"
#include <cmath>

float	vec_scale(sf::Vector2f const &vec)
{
	return (std::sqrt(vec.x * vec.x + vec.y * vec.y));
}

int main()
{
	sf::RenderWindow win(sf::VideoMode(1200,1200), "Do No Work");

	sf::RectangleShape rect({50.f, 50.f});

	float			v_max = 0.1;
	float			v_scale;
	sf::Vector2f	v{};

	while (win.isOpen())
	{

		sf::Event event;
		while (win.pollEvent(event))
		{
			if (event.type == sf::Event::Closed)
				win.close();
			if (event.type == sf::Event::KeyPressed) {
				if (event.key.code == sf::Keyboard::Escape)
					win.close();
			}
		}

		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
			v.y = 1;
		else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
			v.y = -1;
		else
			v.y = 0;
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
			v.x = 1;
		else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
			v.x = -1;
		else
			v.x = 0;

		v_scale = vec_scale(v);
		if (v_scale)
		{
			v_scale = v_max / v_scale;
			v.x *= v_scale;
			v.y *= v_scale;
		}
		rect.move(v.x, v.y);

		win.clear();
		win.draw(rect);
		win.display();
	}

	return (0);
}
