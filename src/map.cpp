#include "map.hpp"


Map::Map(){
    Map::createMap();
    Map::printMap();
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
    _width = layout.empty() ? 0 : layout[0].size();
}


void Map::drawMap(sf::RenderWindow& window, float tileSize) const
{
    sf::RectangleShape tile(sf::Vector2f(tileSize, tileSize));
    
    for (int y = 0; y < _height; ++y) {
        for (int x = 0; x < _width; ++x) {
            tile.setPosition(x * tileSize, y * tileSize);
            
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
            
            // tile.setOutlineThickness(1.0f);
            tile.setOutlineColor(sf::Color(128, 128, 128));
            
            window.draw(tile);
        }
    }
}

