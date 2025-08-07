#include "Personaje.h"
#include <SFML/Window/Keyboard.hpp>
#include <iostream>


Personaje::Personaje(sf::Texture& texturaVivo, sf::Texture& deathTexture, SoundManager* soundManager, float cadencia, float velocidadProyectil)
    : Entity(texturaVivo),
      deathTexture(&deathTexture),
      arma(cadencia, velocidadProyectil, soundManager)
{
    setSpeed(200.f);
    int ancho = texturaVivo.getSize().x / 4;
    int alto = texturaVivo.getSize().y;
    setFrameSize(ancho, alto);
    setTotalFrames(4);
    setSpriteTextureRect(sf::IntRect(0, 0, ancho, alto));
    setSpriteOrigin(ancho / 2.f, alto / 2.f);
}


SaveData Personaje::generarSaveData(const std::string& nombreJugador) const {
    auto pos = getPosition();
    return SaveData(
        nombreJugador,
        pos.x, pos.y,
        vida, vidaMaxima,
        xp, xpParaSubir,
        nivel,
        danio,
        score
    );
}

// Restaura cada campo desde el registro binario
void Personaje::cargarDesdeSaveData(const SaveData& data) {
    setPosition({ data.getX(), data.getY() });
    vida        = data.getVida();
    vidaMaxima  = data.getVidaMaxima();
    xp          = data.getXP();
    xpParaSubir = data.getXPParaSubir();
    nivel       = data.getNivel();
    danio       = data.getDanio();
    score       = data.getScore();

    // Asegura que la barra de vida, animaciones, etc., estén al tanto del nuevo estado
    // (por ejemplo, podrías actualizar el HUD aquí)
}
void Personaje::update(float deltaTime, sf::View& view) {
    if ((estaRecibiendoDanio || estaSiendoCurado || estaRecolectandoXP) && flashClock.getElapsedTime().asMilliseconds() > 250) {
        sprite.setColor(sf::Color::White);
        estaRecibiendoDanio = false;
        estaSiendoCurado = false;
        estaRecolectandoXP = false;

    }
    if (muerto) {
        reproducirAnimacionMuerte(deltaTime);
        return;
    }
    arma.update(deltaTime);
    mover(deltaTime, view);
    actualizarAnimacion();
}

void Personaje::mover(float deltaTime, sf::View& view) {
    estaMoviendo = false;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::W) || sf::Keyboard::isKeyPressed(sf::Keyboard::Up)) {
        move({0, -getSpeed() * deltaTime});
        estaMoviendo = true;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::S) || sf::Keyboard::isKeyPressed(sf::Keyboard::Down)) {
        move({0, getSpeed() * deltaTime});
        estaMoviendo = true;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) {
        move({-getSpeed() * deltaTime, 0});
        estaMoviendo = true;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) {
        move({getSpeed() * deltaTime, 0});
        estaMoviendo = true;
    }
}

void Personaje::actualizarAnimacion() {
    if (getClock().getElapsedTime() >= getFrameTime()) {
        setCurrentFrame((getCurrentFrame() + 1) % getTotalFrames());
        setSpriteTextureRect(sf::IntRect(getCurrentFrame() * getFrameWidth(), 0, getFrameWidth(), getFrameHeight()));
        getClock().restart();
    }
}

void Personaje::reproducirAnimacionMuerte(float deltaTime) {
    if (clock.getElapsedTime() >= frameTime && currentFrame < frameInicioMuerte + totalFramesMuerte) {
        sprite.setTextureRect(sf::IntRect(currentFrame * frameWidth, 0, frameWidth, frameHeight));
        currentFrame++;
        clock.restart();
    }
}
void Personaje::recibirDanio(int cantidad) {
    vida -= cantidad;
    if (vida < 0)
        vida = 0;

    if (vida == 0 && !muerto) {

        kill();
    }
    sprite.setColor(sf::Color::Red);
    estaRecibiendoDanio = true;
    flashClock.restart();
}

void Personaje::curar(int cantidad) {
    vida += cantidad;
    if (vida > 100)
        vida = 100;
    sprite.setColor(sf::Color::Green);
    estaSiendoCurado = true;
    flashClock.restart();
}

void Personaje::ganarXP(int cantidad) {
    xp += cantidad;
    sprite.setColor(sf::Color(100, 200, 255));
    estaRecolectandoXP = true;
    flashClock.restart();
    while (xp >= xpParaSubir) {
        xp -= xpParaSubir;
        subirNivel();
    }
}
void Personaje::subirNivel() {
    nivel++;

    xpParaSubir = static_cast<int>(xpParaSubir * factorEscaladoXP);
    vida = 100;
    vidaMaxima += 10;
    velocidad += 5.f;
    vida = vidaMaxima;
    danio = 1 + static_cast<int>(nivel * 1.f);
    std::cout << "¡Subiste al nivel " << nivel << "! Vida: " << vidaMaxima << ", Daño: " << danio << ", Velocidad: " << velocidad << ", Próxima XP: " << xpParaSubir << "\n";

    sprite.setColor(sf::Color(255, 215, 0));
    estaRecolectandoXP = true;
    flashClock.restart();

}
void Personaje::kill() {
    alive = false;
    muerto = true;
    currentFrame = 0;

    if (deathTexture)
        sprite.setTexture(*deathTexture);

    int anchoTextura = deathTexture->getSize().x;
    frameWidth = anchoTextura / totalFramesMuerte;
    frameHeight = deathTexture->getSize().y;

    sprite.setTextureRect(sf::IntRect(0, 0, frameWidth, frameHeight));
    sprite.setOrigin(frameWidth / 2.f, frameHeight * 0.7f);

    clock.restart();
}

bool Personaje::estaMuerto() const {
    return muerto;
}

void Personaje::agregarScore(int cantidad) {
     score += cantidad;
}

int Personaje::getScore() const{
     return score;
}

int Personaje::getVidaMaxima() const {
    return vidaMaxima;
}

float Personaje::getVelocidad() const {
    return velocidad;
}

int Personaje::getDanio() const {
    return danio;
}

int Personaje::getVida() const { return vida; }
int Personaje::getNivel() const { return nivel; }
int Personaje::getXP() const { return xp; }
int Personaje::getXPParaSubir() const { return xpParaSubir; }
int Personaje::getCurrentFrame() const {return Entity::getCurrentFrame();}

int Personaje::getFrameInicioMuerte() const { return frameInicioMuerte; }

sf::Vector2f Personaje::getPosition() const {
    return Entity::getPosition();
}

Arma& Personaje::getArma() {
    return arma;
}
