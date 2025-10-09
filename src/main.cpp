#include <cmath>
#include "Player.hpp"
#include "Map.hpp"
#include "Sanity.hpp"
#include "Boss.hpp"
#include "Utils.hpp"

#define DEADZONE	0.2f
#define PLAYERSIZE 75.0f

static float	vec_len(sf::Vector2f const &vec)
{
	return (std::sqrt(vec.x * vec.x + vec.y * vec.y));
}

bool setupText(sf::Text& text, sf::Font& font, float x = 10.0f, float y = 10.0f, 
               unsigned int size = 24, sf::Color color = sf::Color::Red)
{
	if (!font.loadFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf")) {
		std::cout << "Warning: Could not load font, text may not display properly" << std::endl;
		return false;
	}
	
	text.setFont(font);
	text.setCharacterSize(size);
	text.setFillColor(color);
	text.setPosition(x, y);
	return true;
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
    Map gameMap;
	sf::RenderWindow win(sf::VideoMode(GAME_WIDTH, GAME_HEIGHT), "Do No Work");

	Player	p;
    p.setFillColor(sf::Color::Yellow);
    p.setSize({PLAYERSIZE, PLAYERSIZE});

    p.setStartPosition(gameMap);
    
    Sanity sanity(0, 0);

	Boss boss;

	sf::Vector2f	input{};
	sf::Clock	clock;
	sf::Clock 	gameClock;
	sf::Clock 	BossClock;
	sf::Clock 	scoreClock;
	
	sf::Text text;
	sf::Font font;
	setupText(text, font);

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
		std::cout << "pos: " << p.getPosition().x << " " << p.getPosition().y << "\n";

		p.update(input, dt.asSeconds(), gameMap);

		sf::Vector2f playerCenter = p.getPosition() + sf::Vector2f(PLAYERSIZE / 2.0f, PLAYERSIZE / 2.0f);
		sf::Vector2f startCenter = gameMap.getStartPosition();
		float distanceToStart = Math::distance(playerCenter, startCenter);
		
		if (distanceToStart < TILE_SIZE / 4.0f) {
			scoreClock.restart();
		}

		boss.update(dt.asSeconds());
		if (boss.canSeePlayer(p.getPosition(), gameMap)) {
			if(BossClock.getElapsedTime().asSeconds() > 1) {
				std::cout << "Boss sees the player!" << std::endl;
				break;
			}
        } else {
            BossClock.restart();
        }
		text.setString("Time: " + std::to_string(static_cast<int>(gameClock.getElapsedTime().asSeconds())) + "s" + " | Score: " + std::to_string(static_cast<int>(scoreClock.getElapsedTime().asSeconds())));
        
		win.clear();
        gameMap.drawMap(win);
		win.draw(p);
        boss.draw(win);
		win.draw(text);
		win.display();
	}

	std::cout << "Game Over! You survived for " << static_cast<int>(gameClock.getElapsedTime().asSeconds()) << " seconds." << std::endl;
	std::cout << "Final Score: " << static_cast<int>(scoreClock.getElapsedTime().asSeconds()) << std::endl;

	return (0);
}
