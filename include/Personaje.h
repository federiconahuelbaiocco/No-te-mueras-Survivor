#pragma once
#include "Entity.h"
#include "Arma.h"
#include "SaveData.h"
#include <SFML/Graphics.hpp>

class Personaje : public Entity {
public:
    Personaje(sf::Texture& playerTexture, sf::Texture& deathTexture, SoundManager* soundManager, float cadencia = 0.8f, float velocidadProyectil = 600.f);
    void update(float deltaTime, sf::View& view) override;
    sf::Vector2f getPosition() const;
    bool estaMoviendo = false;

    // Empaqueta el estado actual en un SaveData
    SaveData generarSaveData(const std::string& nombreJugador) const;

    // Restaura estado desde un SaveData
    void cargarDesdeSaveData(const SaveData& data);


    sf::Clock flashClock;
    bool estaRecibiendoDanio = false;
    void recibirDanio(int cantidad);
    bool estaSiendoCurado = false;
    bool estaRecolectandoXP = false;

    void curar(int cantidad);
    void ganarXP(int cantidad);
    void subirNivel();
    void kill() override;

    int getVidaMaxima() const;
    float getVelocidad() const;
    int getDanio() const;

    int getVida() const;
    int getNivel() const;
    int getXP() const;
    int getXPParaSubir() const;

    bool estaMuerto() const;

    void reproducirAnimacionMuerte(float deltaTime);
    int getCurrentFrame() const;
    int getFrameInicioMuerte() const;
    Arma& getArma();

    int score = 0;
    void agregarScore(int cantidad);
    int getScore() const;

private:
    void mover(float deltaTime, sf::View& view);
    void actualizarAnimacion();


    int vida = 100;
    int xp = 0;
    int nivel = 1;
    int xpParaSubir = 100;
    int danio = 1;
    float factorEscaladoXP = 1.25f;
    int vidaMaxima = 100;
    float velocidad = 50.f;

    sf::Texture* deathTexture = nullptr;
    Arma arma;

    bool muerto = false;
    int frameInicioMuerte = 0;
    int totalFramesMuerte = 4;
};
