#include "Boss.h"
#include <cmath>

Boss::Boss(sf::Texture& texture, const sf::Vector2f& posicionInicial, float velocidad, float escala, int vidaInicial)
    : Entity(texture), vida(vidaInicial)
{
    setSpritePosition(posicionInicial);
    setSpeed(velocidad);
    setSpriteScale(escala, escala);

    int anchoFrame = texture.getSize().x / 6;
    int altoFrame = texture.getSize().y;
    setFrameSize(anchoFrame, altoFrame);
    setTotalFrames(6);

    setSpriteTextureRect(sf::IntRect(0, 0, anchoFrame, altoFrame));
    setSpriteOrigin(anchoFrame / 2.f, altoFrame / 2.f);

    escalaBase = 1.5f;
}

void Boss::update(float deltaTime, sf::View& view) {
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

void Boss::actualizarAnimacion() {
    float escalaActual = std::abs(getSpriteScale().x);
    float factorEscala = escalaActual / escalaBase;

    sf::Time velocidadAjustada = getFrameTime() * factorEscala;

    if (getClock().getElapsedTime() >= velocidadAjustada) {
        setCurrentFrame((getCurrentFrame() + 1) % getTotalFrames());
        setSpriteTextureRect(sf::IntRect(getCurrentFrame() * getFrameWidth(), 0, getFrameWidth(), getFrameHeight()));
        getClock().restart();
    }
}
void Boss::kill() {
    Entity::kill();

    if (entityManager && xpTexture) {
        for (int i = 0; i < 20; ++i) {
            sf::Vector2f offset(rand() % 100 - 50.f, rand() % 100 - 50.f);
            entityManager->spawnGema(*xpTexture, getPosition() + offset);
        }

    }
}

void Boss::recibirDanio(int cantidad) {
    vida -= cantidad;
    getSprite().setColor(sf::Color(255, 100, 100));
    if (vida <= 0)
        kill();
}

void Boss::setDrop(EntityManager* manager, sf::Texture* texturaXP) {
    entityManager = manager;
    xpTexture = texturaXP;
}
