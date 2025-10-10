#include "Map.hpp"
#include <fstream>
#include <iostream>
#include <string>


Map::Map(std::string filename){
    loadFromFile(filename);
}

void Map::loadFromFile(std::string filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open map file " << filename << std::endl;
        return;
    }
    _mapData.clear();
    std::string line;
    while (std::getline(file, line)) {
        std::vector<int> row;
        for (char ch : line) {
            switch (ch) {
                case '0':
                    row.push_back(static_cast<int>(TileType::EMPTY));
                    break;
                case '1':
                    row.push_back(static_cast<int>(TileType::WALL));
                    break;
                case '2':
                    row.push_back(static_cast<int>(TileType::START));
                    break;
                case '3':
                    row.push_back(static_cast<int>(TileType::COFFEE));
                    break;
                default:
                    row.push_back(static_cast<int>(TileType::EMPTY));
                    break;
            }
        }
        _mapData.push_back(row);
    }
    _height = _mapData.size();
    _width = _height > 0 ? _mapData[0].size() : 0;
    file.close();
}


void Map::drawMap(sf::RenderWindow& window, sf::Texture* text) const
{
    sf::RectangleShape tile(sf::Vector2f(TILE_SIZE, TILE_SIZE));
	sf::IntRect wall = {7 * 32, 32, 48, 64};
	sf::IntRect floor = {0, 32 * 8, 16, 16};
	sf::IntRect desk = {32, 4 * 32, 48, 32};
	tile.setTexture(text);

    for (int y = 0; y < _height; ++y) {
        for (int x = 0; x < _width; ++x) {
            tile.setPosition(x * TILE_SIZE, y * TILE_SIZE);

            switch (static_cast<TileType>(_mapData[y][x])) {
                case TileType::EMPTY:
					tile.setTextureRect(floor);
                    tile.setFillColor(sf::Color::White);
                    break;
                case TileType::WALL:
					tile.setTextureRect(wall);
                    //tile.setFillColor(sf::Color::Black);
                    break;
                case TileType::START:
					tile.setTextureRect(desk);
                    //tile.setFillColor(sf::Color(150, 75, 0));
                    break;
                case TileType::COFFEE:
                    tile.setTextureRect(floor);
                    tile.setFillColor(sf::Color::White);
            }

            tile.setOutlineThickness(1.0f);
            tile.setOutlineColor(sf::Color(128, 128, 128));

            window.draw(tile);
        }
    }
}

bool Map::canMoveTo(sf::Vector2f position, sf::Vector2f size) const {
    sf::Vector2f corners[4] = {
		sf::Vector2f(position.x - size.x / 2, position.y - size.y / 2),
		sf::Vector2f(position.x + size.x / 2, position.y - size.y / 2),
		sf::Vector2f(position.x - size.x / 2, position.y + size.y / 2),
		sf::Vector2f(position.x + size.x / 2, position.y + size.y / 2)
    };

    for (int i = 0; i < 4; i++) {
        sf::Vector2f tilePos = worldToTile(corners[i]);
        if (isWall(static_cast<int>(tilePos.x), static_cast<int>(tilePos.y))) {
			return false;
        }
    }
    return true;
}

sf::Vector2f Map::getStartPosition() const {

    for (int y = 0; y < _height; ++y) {
        for (int x = 0; x < _width; ++x) {
            if (_mapData[y][x] == static_cast<int>(TileType::START)) {
                return sf::Vector2f(
                    x * TILE_SIZE + (TILE_SIZE / 2.0f), 
                    y * TILE_SIZE + (TILE_SIZE / 2.0f)
                );
            }
        }
    }
    return sf::Vector2f(
        TILE_SIZE + (TILE_SIZE / 2.0f), 
        TILE_SIZE + (TILE_SIZE / 2.0f)
    );
}

sf::Vector2f Map::getCoffeePosition() const {
    for (int y = 0; y < _height; ++y) {
        for (int x = 0; x < _width; ++x) {
            if (_mapData[y][x] == static_cast<int>(TileType::COFFEE)) {
                return sf::Vector2f(
                    x * TILE_SIZE + (TILE_SIZE / 2.0f), 
                    y * TILE_SIZE + (TILE_SIZE / 2.0f)
                );
            }
        }
    }
    return sf::Vector2f(-1, -1);
}

sf::Vector2f Map::worldToTile(sf::Vector2f worldPos) const {
    return sf::Vector2f(worldPos.x / TILE_SIZE, worldPos.y / TILE_SIZE);
}

sf::Vector2f Map::tileToWorld(sf::Vector2f tilePos) const {
    return sf::Vector2f(tilePos.x * TILE_SIZE, tilePos.y * TILE_SIZE);
}
