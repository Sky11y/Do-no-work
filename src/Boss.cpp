#include "Boss.hpp"
#include "Map.hpp"
#include "Player.hpp"
#include "Utils.hpp"
#include <iostream>
#include <cmath>

#define BOSS_SIZE 50.0f
#define VISION_RANGE 1000.0f
#define VISION_ANGLE 120.0f




Boss::Boss()
	: speed(250.0f), direction(sf::Vector2f(0.f, 0.f)), dirVector(sf::Lines, 2)
{
	circle.setRadius(BOSS_SIZE);
	circle.setFillColor(sf::Color::Green);
	
	setupPath();
	
	sf::Vector2f offset = {pos.x + BOSS_SIZE, pos.y + BOSS_SIZE};
	dirVector[0].position = offset;
	dirVector[0].color = sf::Color::Red;
	dirVector[1].position = dirVector[0].position + direction * 50.f;
	dirVector[1].color = sf::Color::Red;
}

Boss::Boss(std::vector<sf::Vector2i> pathPoints)
	: speed(250.0f), direction(sf::Vector2f(0.f, 0.f)), dirVector(sf::Lines, 2)
{
	circle.setRadius(BOSS_SIZE);
	circle.setFillColor(sf::Color::Green);
	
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
	
	sf::Vector2f offset = {pos.x + BOSS_SIZE, pos.y + BOSS_SIZE};
	dirVector[0].position = offset;
	dirVector[0].color = sf::Color::Red;
	dirVector[1].position = dirVector[0].position + direction * 50.f;
	dirVector[1].color = sf::Color::Red;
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
		circle.setPosition(pos);
		if (_path.waypoints.size() > 1) {
			targetPos = tileToWorldPos(_path.waypoints[1].x, _path.waypoints[1].y);
			_path.movingToTarget = true;
			moveToNextWaypoint();
		}
	}
}


bool Boss::canSeePlayer(const sf::Vector2f& playerPos, const Map& map) const {
    const sf::Vector2f bossCenter = pos + sf::Vector2f(circle.getRadius(), circle.getRadius());
    const sf::Vector2f toPlayer = playerPos - bossCenter;
    const sf::Vector2f directionToPlayer = Math::normalize(toPlayer);

    const float dot = Math::dot(direction, directionToPlayer);
    const float cosFovHalf = std::cos(VISION_ANGLE * 3.14159f / 180.f);

    if (dot < cosFovHalf)
        return false;

    return hasLineOfSight(bossCenter, playerPos, map);
}

bool Boss::hasLineOfSight(const sf::Vector2f& from, const sf::Vector2f& to, const Map& map) const {
    const sf::Vector2f delta = to - from;
    const float totalDistance = Math::length(delta);
    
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


sf::Vector2f Boss::tileToWorldPos(int x, int y) const {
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

void Boss::update(float dt) {
	sf::Vector2f movement = direction * speed * dt;
	pos += movement;
	
	float distanceToTarget = Math::distance(pos, targetPos);
	if (distanceToTarget <= 5.0f) 
    {
        _path.currentWaypoint = (_path.currentWaypoint + 1) % _path.waypoints.size();
        targetPos = tileToWorldPos(_path.waypoints[_path.currentWaypoint].x, _path.waypoints[_path.currentWaypoint].y);
        moveToNextWaypoint();
	}
	
	sf::Vector2f offset = {pos.x + circle.getRadius(), pos.y + circle.getRadius()};
	dirVector[0].position = offset;
	dirVector[0].color = sf::Color::Red;
	dirVector[1].position = dirVector[0].position + direction * (circle.getRadius() * 10);
	dirVector[1].color = sf::Color::Red;
    circle.setPosition(pos);
}

void Boss::draw(sf::RenderWindow& win) const{
	win.draw(circle);
	win.draw(dirVector);
}
