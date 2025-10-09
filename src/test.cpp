#include "test.hpp"
#include <cmath>
#include <Player.hpp>

#define DEADZONE	0.2f

static float	vec_len(sf::Vector2f const &vec)
{
	return (std::sqrt(vec.x * vec.x + vec.y * vec.y));
}

sf::Vector2f	get_input()
{
	sf::Vector2f	keyboard{};
	sf::Vector2f	joystick{};

	if (	sf::Keyboard::isKeyPressed(sf::Keyboard::Down)
		||	sf::Keyboard::isKeyPressed(sf::Keyboard::S))
		keyboard.y = 1;
	else if (	sf::Keyboard::isKeyPressed(sf::Keyboard::Up)
			||	sf::Keyboard::isKeyPressed(sf::Keyboard::W))
		keyboard.y = -1;
	else
		keyboard.y = 0;
	if (	sf::Keyboard::isKeyPressed(sf::Keyboard::Right)
		||	sf::Keyboard::isKeyPressed(sf::Keyboard::D))
		keyboard.x = 1;
	else if (	sf::Keyboard::isKeyPressed(sf::Keyboard::Left)
			||	sf::Keyboard::isKeyPressed(sf::Keyboard::A))
		keyboard.x = -1;
	else
		keyboard.x = 0;

	joystick.x = sf::Joystick::getAxisPosition(0, sf::Joystick::Axis::X) * 0.01;
	joystick.y = sf::Joystick::getAxisPosition(0, sf::Joystick::Axis::Y) * 0.01;

	float joystick_scale = vec_len(joystick);
	if (joystick_scale < DEADZONE)
		joystick *= 0.0f;
	else
		joystick_scale = (joystick_scale - DEADZONE) / (1 - DEADZONE);
	if (joystick.x || joystick.y)
	{
		joystick *= joystick_scale / vec_len(joystick);	// Normalize
		return joystick;
	}
	return keyboard;
}

int main()
{
	sf::RenderWindow win(sf::VideoMode(1200,1200), "Do No Work");

	Player	p;
	p.setSize({50.0f, 50.0f});

	sf::Vector2f	input{};

	sf::Clock	clock;

	while (win.isOpen())
	{
		sf::Time dt = clock.restart();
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

		input = get_input();

		std::cout << "input: " << input.x << " " << input.y << "\n";

		p.update(input, dt.asSeconds());

		win.clear();
		win.draw(p);
		win.display();
	}

	return (0);
}
