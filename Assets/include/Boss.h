#pragma once
#include "Entity.h"
#include "EntityManager.h"
#include "Enemigo.h"


class Boss : public Entity {
public:
    Boss(sf::Texture& texture, const sf::Vector2f& posicionInicial, float velocidad = 50.f, float escala = 3.f, int vidaInicial = 20);


    void update(float deltaTime, sf::View& view) override;
    void recibirDanio(int cantidad) override;

    sf::Clock clockAtaque;
    float intervaloAtaque = 2.5f;

    void setDrop(EntityManager* manager, sf::Texture* texturaXP);
    void kill() override;


private:
    void actualizarAnimacion();
    float escalaBase = 1.5f;
    int vida;
    EntityManager* entityManager = nullptr;
    sf::Texture* xpTexture = nullptr;
};
