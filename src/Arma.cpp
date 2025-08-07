#include "Arma.h"
#include <cmath>
#include <stdexcept>

Arma::Arma(float cadenciaDisparo, float velocidadProyectil, SoundManager* soundManager)
    : tiempoEntreDisparos(cadenciaDisparo),
      velocidadProyectil(velocidadProyectil),
      soundManager(soundManager)
{
    if (!texturaArma.loadFromFile("Assets/Weapons/1.png") ||
        !texturaProyectil.loadFromFile("Assets/Weapons/Projectiles/1.png") ||
        !texturaEfectoDisparo.loadFromFile("Assets/Weapons/Effects/6_1.png"))
        throw std::runtime_error("No se pudieron cargar texturas del arma.");

    spriteArma.setTexture(texturaArma);
    int columnas = 9, columnaQueQuiero = 4;
    int anchoFrame = texturaArma.getSize().x / columnas;
    int altoFrame = texturaArma.getSize().y;

    spriteArma.setTextureRect(sf::IntRect(columnaQueQuiero * anchoFrame, 0, anchoFrame, altoFrame));
    spriteArma.setOrigin(anchoFrame / 2.f, altoFrame / 2.f);
}

void Arma::setEntityManager(EntityManager* manager) {
    entityManager = manager;
}

void Arma::update(float deltaTime) {
    tiempoDesdeUltimoDisparo += deltaTime;
}

void Arma::render(sf::RenderWindow& window) const {
    window.draw(spriteArma);
}

void Arma::setPosicion(sf::Vector2f posicion) {
    spriteArma.setPosition(posicion);
}

void Arma::apuntarHacia(sf::Vector2f objetivo) {
    sf::Vector2f dir = objetivo - spriteArma.getPosition();
    float angulo = std::atan2(dir.y, dir.x) * 180.f / 3.14159f;
    spriteArma.setRotation(angulo);
}

void Arma::disparar(sf::Vector2f desde, sf::Vector2f direccion) {
    if (tiempoDesdeUltimoDisparo >= tiempoEntreDisparos && entityManager) {
        Proyectil* nuevo = new Proyectil(
            texturaProyectil,
            getPuntaDelArma(),
            direccion,
            velocidadProyectil,
            texturaEfectoDisparo
        );

        entityManager->add(nuevo);
        tiempoDesdeUltimoDisparo = 0.f;

        if (soundManager)
            soundManager->playDisparoSoundEffect();
    }
}

sf::Vector2f Arma::getPuntaDelArma() const {
    sf::FloatRect bounds = spriteArma.getLocalBounds();
    sf::Vector2f localTip(bounds.width, bounds.height / 2.f);
    return spriteArma.getTransform().transformPoint(localTip);
}

sf::Vector2f Arma::direccionHaciaMasCercano(sf::Vector2f desde, const std::vector<sf::Vector2f>& enemigos) const {
    float menorDistancia = std::numeric_limits<float>::max();
    sf::Vector2f objetivo;

    for (const auto& pos : enemigos) {
        float d = std::hypot(pos.x - desde.x, pos.y - desde.y);
        if (d < menorDistancia) {
            menorDistancia = d;
            objetivo = pos;
        }
    }

    sf::Vector2f direccion = objetivo - desde;
    float mag = std::sqrt(direccion.x * direccion.x + direccion.y * direccion.y);
    return (mag != 0.f) ? direccion / mag : sf::Vector2f(1.f, 0.f);
}
