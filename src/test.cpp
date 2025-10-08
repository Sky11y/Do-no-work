#include "test.hpp"

int main()
{
	sf::RenderWindow win(sf::VideoMode(200,200), "Do No Work");
	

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

		win.clear();
		win.display();
	}

	return (0);
}
