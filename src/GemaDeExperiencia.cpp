#include "GemaDeExperiencia.h"
#include <cmath>

GemaDeExperiencia::GemaDeExperiencia(sf::Texture& texture, sf::Vector2f posicion)
    : Entity(texture)
{
    setSpritePosition(posicion);
    setSpriteScale(2.5f, 2.5f);

    int ancho = texture.getSize().x;
    int alto = texture.getSize().y;
    setFrameSize(ancho, alto);
    setSpriteTextureRect(sf::IntRect(0, 0, ancho, alto));
}

void GemaDeExperiencia::update(float deltaTime, sf::View& view) {
    float offset = std::sin(getClock().getElapsedTime().asSeconds() * 2.f) * 0.5f;
    move({0.f, offset});
}
