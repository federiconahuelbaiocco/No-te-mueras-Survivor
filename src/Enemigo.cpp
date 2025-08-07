#include "Enemigo.h"
#include <cmath>

Enemigo::Enemigo(sf::Texture& texture, const sf::Vector2f& posicionInicial, float velocidad, float escala, int vidaInicial)
    : Entity(texture, posicionInicial, velocidad, escala), vida(vidaInicial)
{
    setSpritePosition(posicionInicial);
    setSpeed(velocidad);

    int anchoFrame = 192 / 4;
    int altoFrame = 48;
    setFrameSize(anchoFrame, altoFrame);
    setTotalFrames(4);

    setSpriteScale(escala, escala);
    setSpriteTextureRect(sf::IntRect(0, 0, anchoFrame, altoFrame));
    setSpriteOrigin(anchoFrame / 2.f, altoFrame / 2.f);

    escalaBase = escala;
}

void Enemigo::update(float deltaTime, sf::View& view) {
    sf::Vector2f playerPos = view.getCenter();
    sf::Vector2f currentPos = getPosition();
    sf::Vector2f direction = playerPos - currentPos;

    float length = std::sqrt(direction.x * direction.x + direction.y * direction.y);
    if (length != 0)
        direction /= length;

    float escalaX = direction.x < 0 ? -std::abs(getSpriteScale().x) : std::abs(getSpriteScale().x);
    setSpriteScale(escalaX, getSpriteScale().y);

    move(direction * getSpeed() * deltaTime);
    actualizarAnimacion();
}

void Enemigo::actualizarAnimacion() {
    float escalaActual = std::abs(getSpriteScale().x);
    float factorEscala = escalaActual / escalaBase;
    sf::Time velocidadAjustada = getFrameTime() * factorEscala;

    if (getClock().getElapsedTime() >= velocidadAjustada) {
        setCurrentFrame((getCurrentFrame() + 1) % getTotalFrames());
        setSpriteTextureRect(sf::IntRect(getCurrentFrame() * getFrameWidth(), 0, getFrameWidth(), getFrameHeight()));
        getClock().restart();
    }
}

void Enemigo::setDrop(EntityManager* manager, sf::Texture* texturaXP) {
    entityManager = manager;
    xpTexture = texturaXP;
}

void Enemigo::recibirDanio(int cantidad) {
    vida -= cantidad;
    getSprite().setColor(sf::Color(255, 100, 100));

    if (vida <= 0 && !muerto)
        kill();
}

void Enemigo::kill() {
    muerto = true;
    Entity::kill();
    if (entityManager && xpTexture) {
        entityManager->spawnGema(*xpTexture, getPosition());

    }
}
bool Enemigo::isAlive() const {
    return !muerto;
}
void Enemigo::mover(sf::Vector2f desplazamiento) {
    move(desplazamiento);
}
