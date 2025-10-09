#include "Map.hpp"


Map::Map(){
    Map::createMap();
}

void Map::printMap() const {
    for (const auto& row : mapData) {
        for (const auto& tile : row) {
            switch (static_cast<TileType>(tile)) {
                case TileType::EMPTY:
                    std::cout << ".";
                    break;
                case TileType::WALL:
                    std::cout << "#";
                    break;
                case TileType::START:
                    std::cout << "S";
                    break;
            }
        }
        std::cout << std::endl;
    }
}

void Map::createMap() {
    std::vector<std::vector<int>> layout = {
        {1, 1, 1, 1, 1, 1, 1, 1, 1},
        {1, 0, 0, 0, 0, 0, 0, 0, 1},
        {1, 0, 1, 0, 0, 0, 1, 0, 1},
        {1, 0, 1, 0, 2, 0, 1, 0, 1},
        {1, 0, 1, 1, 1, 1, 1, 0, 1},
        {1, 0, 0, 0, 0, 0, 0, 0, 1},
        {1, 1, 1, 1, 1, 1, 1, 1, 1}
    };
    
    mapData = layout;
    _height = layout.size();
    _width = layout[0].size();
    Map::printMap();
}


void Map::drawMap(sf::RenderWindow& window) const
{
    sf::RectangleShape tile(sf::Vector2f(TILE_SIZE, TILE_SIZE));

    for (int y = 0; y < _height; ++y) {
        for (int x = 0; x < _width; ++x) {
            tile.setPosition(x * TILE_SIZE, y * TILE_SIZE);

            switch (static_cast<TileType>(mapData[y][x])) {
                case TileType::EMPTY:
                    tile.setFillColor(sf::Color::White);
                    break;
                case TileType::WALL:
                    tile.setFillColor(sf::Color::Black);
                    break;
                case TileType::START:
                    tile.setFillColor(sf::Color(150, 75, 0));
                    break;
            }
            
            tile.setOutlineThickness(1.0f);
            tile.setOutlineColor(sf::Color(128, 128, 128));
            
            window.draw(tile);
        }
    }
}

bool Map::canMoveTo(sf::Vector2f position, sf::Vector2f size) const {
    sf::Vector2f corners[4] = {
        position,         
        sf::Vector2f(position.x + size.x, position.y),
        sf::Vector2f(position.x, position.y + size.y),
        sf::Vector2f(position.x + size.x, position.y + size.y)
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
            if (mapData[y][x] == static_cast<int>(TileType::START)) {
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

sf::Vector2f Map::worldToTile(sf::Vector2f worldPos) const {
    return sf::Vector2f(worldPos.x / TILE_SIZE, worldPos.y / TILE_SIZE);
}

sf::Vector2f Map::tileToWorld(sf::Vector2f tilePos) const {
    return sf::Vector2f(tilePos.x * TILE_SIZE, tilePos.y * TILE_SIZE);
}

