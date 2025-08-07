#include "Proyectil.h"
#include <cmath>

Proyectil::Proyectil(sf::Texture& texturaProyectil, sf::Vector2f origen, sf::Vector2f dir,
                     float vel, const sf::Texture& texturaEfecto)
    : Entity(texturaProyectil), direccion(dir), velocidad(vel)
{
    sprite.setOrigin(texture.getSize().x / 2.f, texture.getSize().y / 2.f);
    sprite.setRotation(std::atan2(dir.y, dir.x) * 180.f / 3.14159f);
    sprite.setPosition(origen);

    efecto.setTexture(texturaEfecto);
    frameAncho = texturaEfecto.getSize().x / totalFrames;
    frameAlto = texturaEfecto.getSize().y;
    efecto.setTextureRect(sf::IntRect(0, 0, frameAncho, frameAlto));
    efecto.setOrigin(frameAncho, frameAlto / 2.f);
    efecto.setRotation(sprite.getRotation());
    efecto.setPosition(origen + dir * 75.f); // Flash inicial al frente
}

void Proyectil::update(float deltaTime, sf::View& view) {
    sprite.move(direccion * velocidad * deltaTime);

    if (animacionActiva) {
        tiempoAnimacion += deltaTime;
        float tiempoPorFrame = duracionTotal / static_cast<float>(totalFrames);
        int nuevoFrame = static_cast<int>(tiempoAnimacion / tiempoPorFrame);

        if (nuevoFrame != frameActual && nuevoFrame < totalFrames) {
            frameActual = nuevoFrame;
            efecto.setTextureRect(sf::IntRect(frameActual * frameAncho, 0, frameAncho, frameAlto));
        }

        if (tiempoAnimacion >= duracionTotal)
            animacionActiva = false;
    }

    // Eliminación automática fuera de cámara extendida
    sf::Vector2f pos = getPosition();
    sf::Vector2f viewCenter = view.getCenter();
    sf::Vector2f viewSize = view.getSize();
    float margen = 300.f;

    if (pos.x < viewCenter.x - viewSize.x / 2.f - margen ||
        pos.x > viewCenter.x + viewSize.x / 2.f + margen ||
        pos.y < viewCenter.y - viewSize.y / 2.f - margen ||
        pos.y > viewCenter.y + viewSize.y / 2.f + margen)
    {
        kill();
    }
}

void Proyectil::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    if (animacionActiva)
        target.draw(efecto, states);

    target.draw(sprite, states);
}
