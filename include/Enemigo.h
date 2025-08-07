#pragma once
#include "Entity.h"
#include "EntityManager.h"

class Enemigo : public Entity {
public:
    Enemigo(sf::Texture& texture, const sf::Vector2f& posicionInicial, float velocidad = 50.f, float escala = 1.5f, int vidaInicial = 3);

    void update(float deltaTime, sf::View& view) override;
    void mover(sf::Vector2f desplazamiento);
    void recibirDanio(int cantidad) override;
    void kill() override;
    bool isAlive() const override;
    void setDrop(EntityManager* manager, sf::Texture* texturaXP);

    bool estaMuerto() const { return muerto; }
    int getVida() const { return vida; }

    sf::Clock clockAtaque;
    float intervaloAtaque = 2.0f;

private:
    void actualizarAnimacion();
    EntityManager* entityManager = nullptr;
    sf::Texture* xpTexture = nullptr;

    int vida = 5;
    bool muerto = false;
    float escalaBase = 1.5f;
};
