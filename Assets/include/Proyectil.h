#pragma once
#include "Entity.h"

class Proyectil : public Entity {
private:
    sf::Vector2f direccion;
    float velocidad;

    sf::Sprite efecto;
    float tiempoAnimacion = 0.f;
    float duracionTotal = 0.15f;
    int frameActual = 0;
    int totalFrames = 6;
    int frameAncho = 0;
    int frameAlto = 0;
    bool animacionActiva = true;

public:
    Proyectil(sf::Texture& texturaProyectil, sf::Vector2f origen, sf::Vector2f direccion,
              float velocidad, const sf::Texture& texturaEfecto);

    void update(float deltaTime, sf::View& view) override;
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};
