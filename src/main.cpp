#include <cmath>
#include "Player.hpp"
#include "Map.hpp"
#include "Sanity.hpp"
#include "Boss.hpp"
#include "Utils.hpp"
#include <SFML/Audio.hpp>

#define DEADZONE	0.2f
#define PLAYERSIZE 75.0f

std::vector<sf::Vector2i> Level2Path2 =
{
    {18, 1},
    {15, 1},  
    {15, 3},
    {15, 1},
    {12, 1}, 
    {12, 5},
    {18, 5},
};

std::vector<sf::Vector2i> Level3Path1 =
{
    {18, 12},
	{15, 12},  
	{15, 10},
	{15, 12},
	{12, 12}
};

std::vector<sf::Vector2i> Level3Path2 =
{
	{1, 12},
	{4, 12},  
	{4, 10},
	{4, 12},
	{7, 12},
	{7, 12},
	{1, 12}
};

std::vector<sf::Vector2i> Level3Path3 =
{
	{1,5},
	{18,5}
};

std::vector<sf::Vector2i> Level3Path4 =
{
	{1, 8},
	{18, 8}
};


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

std::vector<Boss> setupBosses(sf::Texture* text, int levelNumber)
{
	std::vector<Boss> bosses;
	
	switch(levelNumber) {
		case 1:
			bosses.emplace_back(text); 
			break;
		case 2:
			bosses.emplace_back(text);
			bosses.emplace_back(text, Level2Path2);
			break;
		case 3:
			bosses.emplace_back(text);
			bosses.emplace_back(text, Level2Path2);
			bosses.emplace_back(text, Level3Path1);
			bosses.emplace_back(text, Level3Path2);
			bosses.emplace_back(text, Level3Path3);
			bosses.emplace_back(text, Level3Path4);
			break;
		default:
			bosses.emplace_back(text);
			break;
	}
	
	return bosses;
}


int playLevel(const std::string& mapFile, int levelNumber)
{

	sf::SoundBuffer bossCryBuff;
	(void)bossCryBuff.loadFromFile("sounds/prkl.wav");
	sf::Sound		bossCry(bossCry);
	Map gameMap(mapFile);
	sf::RenderWindow win(sf::VideoMode(GAME_WIDTH, GAME_HEIGHT), "Do No Work");

	Player	p;

    p.setStartPosition(gameMap);
	bool coffeeConsumed = false;
    
	sf::Vector2f	input{};
	sf::Clock	clock;
	sf::Clock 	gameClock;
	sf::Clock 	BossClock;
	sf::Clock 	scoreClock;
	sf::Clock 	coffeeClock;

	sf::Texture textureBoss;
	if (!textureBoss.loadFromFile("textures/boss.png"))
		throw(std::runtime_error("Couldn't load boss texture"));
	std::vector<Boss> bosses = setupBosses(&textureBoss, levelNumber);

	sf::Texture textureMap;
	if (!textureMap.loadFromFile("textures/tiles.png"))
		throw(std::runtime_error("Couldn't load tiles texture"));
	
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

		p.update(input, dt.asSeconds(), gameMap);

		sf::Vector2f playerCenter = p.getPosition() + sf::Vector2f(PLAYERSIZE / 2.0f, PLAYERSIZE / 2.0f);
		sf::Vector2f startCenter = gameMap.getStartPosition();
		sf::Vector2f coffeeCenter = gameMap.getCoffeePosition();
		float distanceToStart = Math::distance(playerCenter, startCenter);
		
		if (distanceToStart < TILE_SIZE / 4.0f) {
			scoreClock.restart();
		}

		float distanceToCoffee = Math::distance(playerCenter, coffeeCenter);
		if (!coffeeConsumed && distanceToCoffee < TILE_SIZE / 4.0f) 
		{
			p.setSpeed(800.0f);
			coffeeConsumed = true;
			coffeeClock.restart();
		}
		if (coffeeConsumed && coffeeClock.getElapsedTime().asSeconds() > 5.0f) 
		{
			p.setSpeed(500.0f);
		}


		bool playerSpotted = false;
		for (auto& boss : bosses) {
			boss.update(dt.asSeconds());
			if (boss.canSeePlayer(p.getPosition(), gameMap)) {
				playerSpotted = true;
				bossCry.play();
			}
		}

		if(p.getHealth() <= 0) {
			std::cout << "Player died!" << std::endl;
			return 1;
		}
		
		if (playerSpotted) {
			if(BossClock.getElapsedTime().asSeconds() > 1) {
				p.setHealth(p.getHealth() - 10);
				BossClock.restart();
				std::cout << "Boss damaged player! Health: " << p.getHealth() << std::endl;
			}
        } else {
            BossClock.restart();
        }
		
		text.setString("Time: " + std::to_string(static_cast<int>(gameClock.getElapsedTime().asSeconds())) + "s" + " | Score: " + std::to_string(static_cast<int>(scoreClock.getElapsedTime().asSeconds())) + " | Health: " + std::to_string((int)p.getHealth()));
		text.setFillColor(playerSpotted ? sf::Color::Red : sf::Color::White);
        if (gameClock.getElapsedTime().asSeconds() >= 30 * levelNumber - 1) {
			std::cout << "Player survived the level!" << std::endl;
			return 0;
		}
		win.clear();
        gameMap.drawMap(win, &textureMap);
		
		if (!coffeeConsumed) {
			sf::Sprite Coffee;
			sf::Texture coffeeTexture;
			if (!coffeeTexture.loadFromFile("textures/coffee.png"))
				throw(std::runtime_error("Couldn't load coffee texture"));
			Coffee.setTexture(coffeeTexture);
			Coffee.setScale({0.5f, 0.5f});
			Coffee.setPosition(gameMap.getCoffeePosition() - sf::Vector2f(TILE_SIZE / 2.0f, TILE_SIZE / 2.0f));
			win.draw(Coffee);
		}
		
		p.draw(win);
		for (const auto& boss : bosses) {
			boss.draw(win);
		}
		
		win.draw(text);
		win.display();
	}

	std::cout << "Game Over! You survived for " << static_cast<int>(gameClock.getElapsedTime().asSeconds()) << " seconds." << std::endl;
	std::cout << "Final Score: " << static_cast<int>(scoreClock.getElapsedTime().asSeconds()) << std::endl;
	return 1;
}

static int makeWindow(const std::string& message) {
    sf::RenderWindow win(sf::VideoMode(1920, 1080), "Do No Work");

    sf::Text title;
    sf::Font font;

    if (!setupText(title, font, 0.f, 0.f, 48, sf::Color::White))
        std::cerr << "Font load failed.\n";

    title.setString(message);

    sf::FloatRect textBounds = title.getLocalBounds();
    title.setPosition(
        (1920.f - textBounds.width) / 2.f - textBounds.left,
        (1080.f - textBounds.height) / 2.f - textBounds.top
    );

    while (win.isOpen()) {
        sf::Event event;
        while (win.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                win.close();
            if (event.key.code == sf::Keyboard::Escape || event.key.code == sf::Keyboard::Space)
                win.close();
        }

        win.clear(sf::Color::Black);
        win.draw(title);
        win.display();
    }

    return 0;
}



int levelSelection()
{
	sf::RenderWindow win(sf::VideoMode(1920, 1080), "Level Selection");
	
	sf::Text title;
	sf::Text level1Text;
	sf::Text level2Text;
	sf::Text level3Text;
	sf::Font font;
	
	setupText(title, font, 900.0f, 200.0f, 48, sf::Color::White);
	title.setString("Select Level");
	
	setupText(level1Text, font, 900.0f, 300.0f, 36, sf::Color::Green);
	level1Text.setString("1 - Level 1");

	setupText(level2Text, font, 900.0f, 350.0f, 36, sf::Color::Green);
	level2Text.setString("2 - Level 2");

	setupText(level3Text, font, 900.0f, 400.0f, 36, sf::Color::Green);
	level3Text.setString("3 - Level 3");
	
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
				if (event.key.code == sf::Keyboard::Num1) {
					win.close();
					return 1;
				}
				if (event.key.code == sf::Keyboard::Num2) {
					win.close();
					return 2;
				}
				if (event.key.code == sf::Keyboard::Num3) {
					win.close();
					return 3;
				}
			}
		}
		
		win.clear(sf::Color::Black);
		win.draw(title);
		win.draw(level1Text);
		win.draw(level2Text);
		win.draw(level3Text);
		win.display();
	}
	
	return 0;
}

void Level1()
{
	if (playLevel("maps/map1.txt", 1) == 1) {
		makeWindow("You got caught! Game Over.");
	} else {
		makeWindow("Congratulations! You have been promoted!");
	}
}

void Level2()
{
	if (playLevel("maps/map2.txt", 2) == 1) {
		makeWindow("You got caught! Game Over.");
	} else {
		makeWindow("Congratulations! You have been promoted!");
	}
}

void Level3()
{
	if (playLevel("maps/map3.txt", 3) == 1) {
		makeWindow("You got caught! Game Over.");
	} else {
		makeWindow("Congratulations! You have been promoted!");
	}
}

int main()
{
	bool gameOn = true;
	makeWindow("You are a worker in a large corporation. \n Your goal is to avoid the bosses and survive to get promoted.");
	while (gameOn) {
		std::cout << "Starting game..." << std::endl;

		int selectedLevel = levelSelection();

		if (selectedLevel == 1) {
			Level1();
		} else if (selectedLevel == 2) {
			Level2();
		} else if (selectedLevel == 3) {
			Level3();
		} else {
			gameOn = false;
		}
	}

}


