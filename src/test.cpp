#include "test.hpp"
#include <cmath>

#define EPSILON	0.00001f

float	vec_len(sf::Vector2f const &vec)
{
	return (std::sqrt(vec.x * vec.x + vec.y * vec.y));
}

int main()
{
	sf::RenderWindow win(sf::VideoMode(1200,1200), "Do No Work");

	sf::RectangleShape rect({50.f, 50.f});

	float			v_max	= 500;
	float			v_scale	= 0;		// 0 - 1
	float			a_max	= 20;
	float			a_scale = 0;
	float			drag	= 20;
	sf::Vector2f	v{};
	sf::Vector2f	a{};
	sf::Vector2f	input{};

	sf::Clock	delta;

	while (win.isOpen())
	{
		sf::Time dt = delta.restart();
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
			input.y = 1;
		else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
			input.y = -1;
		else
			input.y = 0;
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
			input.x = 1;
		else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
			input.x = -1;
		else
			input.x = 0;

		if (input.x || input.y)
			a = input * a_max;		// Accelerate in the input direction
		else
		{
			a = -v * drag;
			v_scale = vec_len(v);
			a_scale = vec_len(a);
			if (a_scale * dt.asSeconds() > v_scale)
				a *= (1.0f / a_scale * v_scale * 0.99f / dt.asSeconds());
		}

		v += a * dt.asSeconds();	// Change of velocity is time times acceleration
		v_scale = vec_len(v);
		if (v_scale > 1)
			v *= 1.0f / v_scale;
		if (v_scale < EPSILON)
			v *= 0.0f;

		std::cout << "v: " << v.x << " " << v.y << "\n";
		std::cout << "a: " << a.x << " " << a.y << "\n";
		rect.move(v.x * v_max * dt.asSeconds(), v.y * v_max * dt.asSeconds());

		win.clear();
		win.draw(rect);
		win.display();
	}

	return (0);
}
