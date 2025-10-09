#include "test.hpp"
#include "Boss.hpp"

int main()
{
	sf::RenderWindow win(sf::VideoMode(1000,1000), "Do No Work");
	
	Boss boss = Boss(500.f, 500.f);
	sf::Clock clock;
	clock.restart();
	float dt;
	while (win.isOpen())
	{
		dt = clock.getElapsedTime().asSeconds();
		clock.restart();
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

		win.clear();
		boss.update(dt);
		boss.draw(win);
		win.display();
	}

	return (0);
}
