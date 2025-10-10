#include "Boss.hpp"
#include "Map.hpp"
#include "Player.hpp"
#include "Utils.hpp"
#include <iostream>
#include <cmath>
#include <stdexcept>

#define BOSS_SIZE 50.0f
#define VISION_RANGE 1000.0f
#define VISION_ANGLE 60.0f

Boss::Boss()
	: speed(250.0f), direction(sf::Vector2f(1.f, 0.f))
{
	if (!texture.loadFromFile("boss.png"))
		throw(std::runtime_error("Couldn't load boss texture"));
	circle.setTexture(&texture);
	circle.setRadius(BOSS_SIZE);
	circle.setOrigin(BOSS_SIZE, BOSS_SIZE);
	float face = atan2(direction.x, direction.y) / (2 * M_PI) * 360;
	circle.setRotation(-face);
	
	setupPath();
	
	visionCone.setPointCount(3);
	visionCone.setFillColor(sf::Color(255, 0, 0, 100));
}

Boss::Boss(std::vector<sf::Vector2i> pathPoints)
	: speed(250.0f), direction(sf::Vector2f(1.f, 0.f))
{
	if (!texture.loadFromFile("boss.png"))
		throw(std::runtime_error("Couldn't load boss texture"));
	circle.setTexture(&texture);
	circle.setRadius(BOSS_SIZE);
	circle.setOrigin(BOSS_SIZE, BOSS_SIZE);
	float face = atan2(direction.x, direction.y) / (2 * M_PI) * 360;
	circle.setRotation(-face);
	
	_path.waypoints = pathPoints;
	if (!_path.waypoints.empty()) {
		pos = tileToWorldPos(_path.waypoints[0].x, _path.waypoints[0].y);
		circle.setPosition(pos);
		if (_path.waypoints.size() > 1) {
			targetPos = tileToWorldPos(_path.waypoints[1].x, _path.waypoints[1].y);
			_path.movingToTarget = true;
			moveToNextWaypoint();
		}
	}
	
	visionCone.setPointCount(3);
	visionCone.setFillColor(sf::Color(255, 0, 0, 100));
}

void Boss::setupPath() {
	_path.waypoints = {
		{1, 1},
        {4, 1},
        {4, 3},
        {4, 1},
		{7, 1},
		{7, 5},
		{1, 5}
	};

	if (!_path.waypoints.empty()) {
		pos = tileToWorldPos(_path.waypoints[0].x, _path.waypoints[0].y);
		circle.setPosition(pos + sf::Vector2f(circle.getOrigin()));
		if (_path.waypoints.size() > 1) {
			targetPos = tileToWorldPos(_path.waypoints[1].x, _path.waypoints[1].y);
			_path.movingToTarget = true;
			moveToNextWaypoint();
		}
	}
}


bool Boss::canSeePlayer(const sf::Vector2f& playerPos, const Map& map)
{
    const sf::Vector2f bossCenter = pos + sf::Vector2f(circle.getRadius(), circle.getRadius());
    const sf::Vector2f toPlayer = playerPos - bossCenter;
    const sf::Vector2f directionToPlayer = Math::normalize(toPlayer);

    const float dot = Math::dot(direction, directionToPlayer);
    const float cosFovHalf = std::cos(VISION_ANGLE * M_PI / 180.f);

    if (dot < cosFovHalf) {
		circle.setFillColor(sf::Color::White);
        return false;
	}

    bool ret = hasLineOfSight(bossCenter, playerPos, map);
	if (ret)
		circle.setFillColor(sf::Color::Red);
	else
		circle.setFillColor(sf::Color::White);
	return ret;
}

bool Boss::hasLineOfSight(const sf::Vector2f& from, const sf::Vector2f& to, const Map& map) const
{
    const sf::Vector2f delta = to - from;
    const float totalDistance = Math::length(delta);
    
	if (totalDistance > circle.getRadius() * 10)
		return false;
    const sf::Vector2f stepDir = Math::normalize(delta);
    const float stepSize = TILE_SIZE * 0.25f;
    const int stepCount = static_cast<int>(totalDistance / stepSize);

    for (int i = 1; i < stepCount; ++i) {
        const sf::Vector2f checkPos = from + stepDir * (stepSize * i);
        const sf::Vector2i tile = static_cast<sf::Vector2i>(map.worldToTile(checkPos));
        
        if (map.isWall(tile.x, tile.y))
            return false;
    }

    return true;
}


sf::Vector2f Boss::tileToWorldPos(int x, int y) const
{
	return sf::Vector2f(
		x * TILE_SIZE + (TILE_SIZE / 2.0f) - circle.getRadius(),
		y * TILE_SIZE + (TILE_SIZE / 2.0f) - circle.getRadius()
	);
}

void Boss::moveToNextWaypoint() {
	sf::Vector2f toTarget = targetPos - pos;
	float distance = Math::length(toTarget);
	
	if (distance > 0.1f) {
		direction = Math::normalize(toTarget);
	} else {
		direction = sf::Vector2f(0.f, 0.f);
	}
}

void Boss::update(float dt)
{
	sf::Vector2f movement = direction * speed * dt;
	pos += movement;
	
	float distanceToTarget = Math::distance(pos, targetPos);
	if (distanceToTarget <= 5.0f) 
    {
        _path.currentWaypoint = (_path.currentWaypoint + 1) % _path.waypoints.size();
        targetPos = tileToWorldPos(_path.waypoints[_path.currentWaypoint].x, _path.waypoints[_path.currentWaypoint].y);
        moveToNextWaypoint();
	}
	
	const float radius = circle.getRadius();
	static const float deg_to_rad = M_PI / 180.f;
	const float FovHalf = VISION_ANGLE / 2 * deg_to_rad;
	float facing_angle = std::atan2(direction.y, direction.x);
	float face = atan2(direction.x, direction.y) / (2 * M_PI) * 360;
	circle.setRotation(-face);
	float left_angle = facing_angle + FovHalf;
	float right_angle = facing_angle - FovHalf;
	sf::Vector2f center = {pos.x + radius, pos.y + radius};
	sf::Vector2f left_point = {std::cos(left_angle), std::sin(left_angle)};
	sf::Vector2f right_point = {std::cos(right_angle), std::sin(right_angle)};

	visionCone.setPoint(0, center);
	visionCone.setPoint(1, center + left_point * radius * 10.f);
	visionCone.setPoint(2, center + right_point * radius * 10.f);
    
	circle.setPosition(pos + sf::Vector2f(BOSS_SIZE, BOSS_SIZE));
}

void Boss::draw(sf::RenderWindow& win) {
	win.draw(visionCone);
	win.draw(circle);
}
