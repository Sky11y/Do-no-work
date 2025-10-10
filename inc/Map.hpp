#pragma once

#include <vector>
#include <iostream>
#include <string>
#include <SFML/Graphics.hpp>

# define TILE_SIZE 128
# define GAME_WIDTH gameMap.getWidth() * TILE_SIZE
# define GAME_HEIGHT gameMap.getHeight() * TILE_SIZE

enum class TileType {
    EMPTY,
    WALL,
    START,
    COFFEE
};

class Map {
public:
    Map(std::string filename);
    void loadFromFile(std::string filename);
    void printMap() const;
    void createMap();
    void drawMap(sf::RenderWindow& window, sf::Texture* text) const;
    int getWidth() const { return _width; }
    int getHeight() const { return _height; }
    bool isWall(int x, int y) const {
        if (y >= 0 && y < _height && x >= 0 && x < _width) {
            return _mapData[y][x] == static_cast<int>(TileType::WALL);
        }
        return true;
    }
    
    bool canMoveTo(sf::Vector2f position, sf::Vector2f size) const;
    sf::Vector2f getStartPosition() const;
    sf::Vector2f getCoffeePosition() const;
    sf::Vector2f worldToTile(sf::Vector2f worldPos) const;
    sf::Vector2f tileToWorld(sf::Vector2f tilePos) const;

private:
    std::vector<std::vector<int>> _mapData;
    int _width = 0;
    int _height = 0;
};