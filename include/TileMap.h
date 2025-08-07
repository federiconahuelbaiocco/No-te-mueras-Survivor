#pragma once
#include <SFML/Graphics.hpp>

class TileMap : public sf::Drawable, public sf::Transformable {
public:
    TileMap() : m_tilesetPtr(nullptr) {}

    bool load(sf::Vector2u tileSize,
              const std::vector<int>& tiles,
              unsigned int width,
              unsigned int height,
              const sf::Texture& tileset);

private:
    virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const;

    sf::VertexArray m_vertices;
    const sf::Texture* m_tilesetPtr;
};
