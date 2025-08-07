#pragma once
#include <vector>
#include "Entity.h"
#include <SFML/Graphics.hpp>

class EntityManager {
private:
    std::vector<Entity*> entities;

    std::vector<sf::Texture*> enemyTextures;
    sf::Texture* xpTexture = nullptr;
    sf::Texture* pocionTexture = nullptr;
    sf::Texture* bossTexture = nullptr;


public:
    EntityManager(){};
    ~EntityManager();

    void update(float deltaTime, sf::View& view);
    void render(sf::RenderWindow& window);
    void add(Entity* entity);
    void removeDead();

    void spawnBoss(sf::Texture& texture, sf::Vector2f posicion);
    void spawnEnemyWave(int cantidadTotal, sf::Vector2f zonaCentro, float radio, float distanciaMinima);

    void spawnPotion(sf::Texture& texture, sf::Vector2f posicion);
    void spawnGema(sf::Texture& texture, sf::Vector2f posicion);
    void setXPTexture(sf::Texture* texture);
    void setEnemyTextures(const std::vector<sf::Texture*>& textures);

    std::vector<Entity*>& getEntities() { return entities; }
    std::vector<Entity*> getHostiles();
    std::vector<sf::Vector2f> getEnemyPositions() const;
};
