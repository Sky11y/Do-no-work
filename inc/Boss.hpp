#include <SFML/Graphics.hpp>
#include <vector>

class Map;

struct Pathing
{
    std::vector<sf::Vector2i> waypoints = {};
	int currentWaypoint = 0;
	bool movingToTarget = false;
};

class Boss
{
public:
	Boss(sf::Texture* text);
	Boss(sf::Texture* text, std::vector<sf::Vector2i> pathPoints);
	~Boss() = default;

	void update(float dt);
	void draw(sf::RenderWindow& win) const;
    bool canSeePlayer(const sf::Vector2f& playerPos, const Map& map);

private:
	void setupPath();
	void moveToNextWaypoint();
	sf::Vector2f tileToWorldPos(int x, int y) const;
	bool hasLineOfSight(const sf::Vector2f& from, const sf::Vector2f& to, const Map& map) const;

	sf::Texture		texture;
	sf::CircleShape circle;
	float			speed;
	sf::Vector2f	direction;
	sf::ConvexShape	visionCone;
	sf::Vector2f	pos;
	sf::Vector2f	targetPos;
	
    Pathing			_path;
};

