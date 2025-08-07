#pragma once
#include <SFML/Graphics.hpp>
#include "SoundManager.h"
#include "EntityManager.h"
#include "Proyectil.h"

class Arma {
private:
    sf::Sprite spriteArma;
    sf::Texture texturaArma;
    sf::Texture texturaProyectil;
    sf::Texture texturaEfectoDisparo;

    float tiempoEntreDisparos = 0.5f;
    float tiempoDesdeUltimoDisparo = 0.f;
    float velocidadProyectil;

    SoundManager* soundManager;
    EntityManager* entityManager = nullptr;

public:
    Arma(float cadenciaDisparo, float velocidadProyectil, SoundManager* soundManager);

    void update(float deltaTime);
    void render(sf::RenderWindow& window) const;

    void setEntityManager(EntityManager* manager);
    void disparar(sf::Vector2f desde, sf::Vector2f direccion);

    void apuntarHacia(sf::Vector2f objetivo);
    void setPosicion(sf::Vector2f posicion);

    sf::Vector2f getPuntaDelArma() const;
    sf::Vector2f direccionHaciaMasCercano(sf::Vector2f desde, const std::vector<sf::Vector2f>& enemigos) const;
};
