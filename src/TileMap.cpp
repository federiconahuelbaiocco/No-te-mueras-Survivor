#include "TileMap.h"
#include <iostream> // Para los mensajes de depuración opcionales

bool TileMap::load(sf::Vector2u tileSize, const std::vector<int>& tiles,
                   unsigned int width, unsigned int height, const sf::Texture& texture)
{
    m_tilesetPtr = &texture;

    m_vertices.setPrimitiveType(sf::Quads);
    m_vertices.resize(width * height * 4);

    int tileCountX = m_tilesetPtr->getSize().x / tileSize.x;
    int tileCountY = m_tilesetPtr->getSize().y / tileSize.y;
    int totalAvailableTiles = tileCountX * tileCountY;

    for (unsigned int i = 0; i < width; ++i)
    {
        for (unsigned int j = 0; j < height; ++j)
        {
            int tileNumber = tiles[i + j * width];

            if (tileNumber < 0 || tileNumber >= totalAvailableTiles) {
                std::cout << "Advertencia: Indice de tile fuera de rango! Usando tile 0." << std::endl;
                tileNumber = 0;
            }

            int tu = tileNumber % tileCountX;
            int tv = tileNumber / tileCountX;

            sf::Vertex* quad = &m_vertices[(i + j * width) * 4];

            quad[0].position = sf::Vector2f(i * tileSize.x, j * tileSize.y);
            quad[1].position = sf::Vector2f((i + 1) * tileSize.x, j * tileSize.y);
            quad[2].position = sf::Vector2f((i + 1) * tileSize.x, (j + 1) * tileSize.y);
            quad[3].position = sf::Vector2f(i * tileSize.x, (j + 1) * tileSize.y);

            quad[0].texCoords = sf::Vector2f(tu * tileSize.x, tv * tileSize.y);
            quad[1].texCoords = sf::Vector2f((tu + 1) * tileSize.x, tv * tileSize.y);
            quad[2].texCoords = sf::Vector2f((tu + 1) * tileSize.x, (tv + 1) * tileSize.y);
            quad[3].texCoords = sf::Vector2f(tu * tileSize.x, (tv + 1) * tileSize.y);
        }
    }

    return true;
}



void TileMap::draw(sf::RenderTarget& target, sf::RenderStates states) const
{
    // Aplica la transformación (posición) de este TileMap
    states.transform *= getTransform();
    if (m_tilesetPtr) {
        states.texture = m_tilesetPtr; // Usa el puntero a la textura
    } else {
         std::cout << "Error: TileMap intentando dibujar sin tileset (puntero es nullptr)!" << std::endl;
        return;
    }

    // Dibuja los vértices usando la textura
    target.draw(m_vertices, states);
}

