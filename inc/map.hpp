#pragma once

#include <vector>
#include <iostream>
#include <SFML/Graphics.hpp>

# define TILE_SIZE 128

enum class TileType {
    EMPTY,
    WALL,
    START
};

class Map {
public:
    Map();
    void printMap() const;
    void createMap();
    void drawMap(sf::RenderWindow& window, float tileSize) const;
    int getWidth() const { return _width; }
    int getHeight() const { return _height; }
    bool isWall(int x, int y) const {
        if (y >= 0 && y < _height && x >= 0 && x < _width) {
            return mapData[y][x] == static_cast<int>(TileType::WALL);
        }
        return false;
    }

private:
    std::vector<std::vector<int>> mapData;
    int _width = 0;
    int _height = 0;
};
