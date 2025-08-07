#include "EntityManager.h"
#include "Enemigo.h"
#include "Boss.h"
#include "PocionDeVida.h"
#include "GemaDeExperiencia.h"
#include "Proyectil.h"
#include <cmath>

EntityManager::~EntityManager() {
    for (auto* e : entities)
        delete e;
    entities.clear();
}

void EntityManager::update(float deltaTime, sf::View& view) {
    for (auto* e : entities)
        e->update(deltaTime, view);

    removeDead();
}

void EntityManager::render(sf::RenderWindow& window) {
    for (auto* e : entities)
        window.draw(*e);

}

void EntityManager::add(Entity* entity) {
    entities.push_back(entity);
}

void EntityManager::removeDead() {
    auto it = entities.begin();
    while (it != entities.end()) {
        if (!(*it)->isAlive()) {
            delete *it;
            it = entities.erase(it);
        } else {
            ++it;
        }
    }
}

void EntityManager::spawnBoss(sf::Texture& texture, sf::Vector2f posicion) {
    //add(new Boss(texture, posicion));
    Boss* jefe = new Boss(texture, posicion);
    jefe->setDrop(this, xpTexture);
    add(jefe);

}

void EntityManager::spawnPotion(sf::Texture& texture, sf::Vector2f posicion) {
    add(new PocionDeVida(texture, posicion));
}

void EntityManager::spawnGema(sf::Texture& texture, sf::Vector2f posicion) {
    add(new GemaDeExperiencia(texture, posicion));
}

void EntityManager::setEnemyTextures(const std::vector<sf::Texture*>& textures) {
    enemyTextures = textures;
}

voidEntityManager::spawnEnemyWave(int cantidadTotal, sf::Vector2f zonaCentro, float radio, float distanciaMinima) {
    if (enemyTextures.empty() || cantidadTotal <= 0)
        return;

    int tipos = enemyTextures.size();
    int porTipo = cantidadTotal / tipos;
    int resto = cantidadTotal % tipos;

    for (int tipo = 0; tipo < tipos; ++tipo) {
        int cantidad = porTipo + (tipo < resto ? 1 : 0);

        for (int i = 0; i < cantidad; ++i) {
            sf::Vector2f posicion;

            do {
                float angle = static_cast<float>(rand()) / RAND_MAX * 2 * 3.14159f;
                float distance = static_cast<float>(rand()) / RAND_MAX * radio;
                sf::Vector2f offset(std::cos(angle) * distance, std::sin(angle) * distance);
                posicion = zonaCentro + offset;
            } while (std::hypot(posicion.x - zonaCentro.x, posicion.y - zonaCentro.y) < distanciaMinima);

            sf::Texture* texture = enemyTextures[tipo];
            float velocidad = 0.f;
            float escala = 1.5f;
            int vidaInicial = 3;

            switch (tipo) {
                case 0: velocidad = 50.f; escala = 1.5f; vidaInicial = 2; break;
                case 1: velocidad = 55.f; escala = 1.5f; vidaInicial = 2; break;
                case 2: velocidad = 30.f; escala = 2.0f; vidaInicial = 5; break;
                case 3: velocidad = 75.f; escala = 1.1f; vidaInicial = 1; break;
                case 4: velocidad = 80.f; escala = 1.8f; vidaInicial = 1; break;
                case 5: velocidad = 70.f; escala = 1.1f; vidaInicial = 2; break;
            }

            Enemigo* nuevo = new Enemigo(*texture, posicion, velocidad, escala, vidaInicial);
            nuevo->setDrop(this, xpTexture);
            add(nuevo);


        }
    }
}


std::vector<Entity*> EntityManager::getHostiles() {
    std::vector<Entity*> hostiles;
    for (auto* entidad : entities) {
        if (dynamic_cast<Enemigo*>(entidad) || dynamic_cast<Boss*>(entidad)) {
            hostiles.push_back(entidad);
        }
    }
    return hostiles;
}


std::vector<sf::Vector2f> EntityManager::getEnemyPositions() const {
    std::vector<sf::Vector2f> posiciones;

    for (const auto& entidad : entities) {
        if ((dynamic_cast<Enemigo*>(entidad) || dynamic_cast<Boss*>(entidad)) && entidad->isAlive()) {
            posiciones.push_back(entidad->getPosition());
        }
    }

    return posiciones;
}

void EntityManager::setXPTexture(sf::Texture* texture) {
    xpTexture = texture;
}
