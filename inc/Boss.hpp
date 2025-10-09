#include <SFML/Graphics.hpp>

class Boss
{
public:
	Boss(float x, float y);
	~Boss() = default;

	void update(float dt);
	void draw(sf::RenderWindow& win);


private:
	sf::CircleShape circle;
	int				speed;
	sf::Vector2f	direction;
	sf::VertexArray	dirVector;
	sf::Vector2f	pos;
	sf::Sprite 		sprite;
	sf::Texture		texture;
};
