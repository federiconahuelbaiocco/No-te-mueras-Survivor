#pragma once
#include <SFML/Graphics.hpp>
#include "ChunkManager.h"
#include "HUD.h"
#include "Personaje.h"
#include "PauseMenu.h"
#include "EntityManager.h"
#include "CollisionManager.h"
#include "SoundManager.h"
#include "Arma.h"
#include "iostream"
#include "rankingManager.h"
#include "Archivo.h"
#include "Menu.h"

//class Archivo;


class Gameplay {
public:
    explicit Gameplay(sf::RenderWindow& win, SoundManager& soundManager, const std::string& nombreJugador);
    ~Gameplay();

    int run();
    float getDuracionPartida() const {return tiempoPartida.getElapsedTime().asSeconds();}
    void setMenu(Menu* m) { menu = m; }
    Personaje* getPersonaje() const;

private:
    sf::RenderWindow& window;
    sf::View view;
    //sf::Sprite backgroundMap;

    SoundManager& soundManager;
    ChunkManager chunkManager;
    HUD* hud = nullptr;
    Personaje* personaje = nullptr;
    PauseMenu pauseMenu;
    Menu* menu = nullptr;
    EntityManager entityManager;
    CollisionManager* collisionManager = nullptr;

    Arma arma;  // ← Arma flotante

    sf::Texture playerTexture;
    sf::Texture deathTexture;
    sf::Texture enemigoTexture1;
    sf::Texture enemigoTexture2;
    sf::Texture enemigoTexture3;
    sf::Texture enemigoTexture4;
    sf::Texture enemigoTexture5;
    sf::Texture enemigoTexture6;
    sf::Texture bossTexture;
    sf::Texture pocionTexture;
    sf::Texture xpTexture;
    sf::Texture hudTexture;
    sf::Texture tilesetTexture;

    sf::Font hudFont;
    sf::Text gameOverText;
    sf::Text salirText;

    bool animacionMuerteTerminada = false;
    bool volverAlMenu = false;
    bool registroGuardado = false;

    sf::Clock tiempoPartida;
    sf::Clock relojPocion;
    float intervaloPocion = 15.f;
    sf::Clock relojBoss;
    float tiempoAparicionBoss = 60.f;
    bool bossSpawneado = false;
    sf::Clock relojEnemyWave;
    float tiempoEntreWaves = 15.f;
    int enemigosPorWave = 30;
    sf::Text bossText;
    sf::Clock relojBossTexto;
    float duracionBossTexto = 4.f;
    bool mostrarBossTexto = false;
    bool seReprodujoSonidoMuerte = false;
    std::string nombreJugador;
    Archivo archivo;


    void handleEvents();
    void update(float deltaTime);
    void render();
};
