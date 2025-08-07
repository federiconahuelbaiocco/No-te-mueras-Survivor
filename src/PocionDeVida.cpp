#include "PocionDeVida.h"
#include <cmath>

PocionDeVida::PocionDeVida(sf::Texture& texture, sf::Vector2f posicion)
    : Entity(texture)
{
    setSpritePosition(posicion);
    setSpriteScale(2.1f, 2.1f);

    int ancho = texture.getSize().x;
    int alto = texture.getSize().y;
    setFrameSize(ancho, alto);
    setSpriteTextureRect(sf::IntRect(0, 0, ancho, alto));
}

void PocionDeVida::update(float deltaTime, sf::View& view)
{
    float offset = std::sin(getClock().getElapsedTime().asSeconds() * 2.f) * 0.5f;
    move({0.f, offset});
}
