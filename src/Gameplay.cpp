#include "Gameplay.h"
#include <cmath>
#include <iostream>
#include "Personaje.h"
#include "SoundManager.h"
#include "rankingManager.h"
#include "Archivo.h"
#include "RegistroRanking.h"


//class Archivo;

Gameplay::Gameplay(sf::RenderWindow& win, SoundManager& soundManager, const std::string& nombreJugador)
    : window(win),
      soundManager(soundManager),
      chunkManager(32, 64),
      pauseMenu(window, soundManager),
      entityManager(),
      arma(10.f, 650.f, &soundManager),
      nombreJugador(nombreJugador)
{
    window.setFramerateLimit(60);
    view.setSize(static_cast<float>(window.getSize().x), static_cast<float>(window.getSize().y));
    view.setCenter(0, 0);

    if (!playerTexture.loadFromFile("Assets/Character/Walk3.png"))
        throw std::runtime_error("No se pudo cargar la textura del personaje.");

    if (!deathTexture.loadFromFile("Assets/Character/Death3.png"))
        throw std::runtime_error("No se pudo cargar la textura de muerte del personaje.");

    if (!enemigoTexture1.loadFromFile("Assets/Enemies/1/RunSD.png"))
        throw std::runtime_error("No se pudo cargar textura de enemigo 1");

    if (!enemigoTexture2.loadFromFile("Assets/Enemies/2/RunSD.png"))
        throw std::runtime_error("No se pudo cargar textura del enemigo 2");

    if (!enemigoTexture3.loadFromFile("Assets/Enemies/3/RunSD.png"))
        throw std::runtime_error("No se pudo cargar textura del enemigo 3");

    if (!enemigoTexture4.loadFromFile("Assets/Enemies/4/RunSD.png"))
        throw std::runtime_error("No se pudo cargar textura del enemigo 4");

    if (!enemigoTexture5.loadFromFile("Assets/Enemies/5/RunSD.png"))
        throw std::runtime_error("No se pudo cargar textura del enemigo 5");

    if (!enemigoTexture6.loadFromFile("Assets/Enemies/6/RunSD.png"))
        throw std::runtime_error("No se pudo cargar textura del enemigo 6");

    if (!bossTexture.loadFromFile("Assets/Enemies/3/RunSD.png"))
        throw std::runtime_error("No se pudo cargar textura del boss");

    if (!pocionTexture.loadFromFile("Assets/Drops/pocion.png"))
        throw std::runtime_error("No se pudo cargar textura de pocion");

    if (!xpTexture.loadFromFile("Assets/Drops/gema.png"))
        throw std::runtime_error("No se pudo cargar textura de la gema");

    if (!hudFont.loadFromFile("Assets/Fonts/font1.ttf"))
        throw std::runtime_error("No se pudo cargar la fuente del HUD.");

    if (!tilesetTexture.loadFromFile("Assets/Mapa/1 Tiles/TileSet2.png"))
    {
        throw std::runtime_error("No se pudo cargar el tileset.");
    }

    personaje = new Personaje(playerTexture, deathTexture, &soundManager);

    collisionManager = new CollisionManager(personaje, &entityManager, &soundManager);


    chunkManager.setTileTexture(tilesetTexture);
    chunkManager.updateChunksAround(personaje->getPosition());

    std::vector<sf::Texture*> enemyTextures =
    {
        &enemigoTexture1, &enemigoTexture2, &enemigoTexture3,
        &enemigoTexture4, &enemigoTexture5, &enemigoTexture6
    };
    entityManager.setXPTexture(&xpTexture);
    entityManager.setEnemyTextures(enemyTextures);
    entityManager.spawnEnemyWave(enemigosPorWave, personaje->getPosition(), 1000.f, 200.f);
    hud = new HUD(personaje);

    gameOverText.setFont(hudFont);
    gameOverText.setString("GAME OVER");
    gameOverText.setCharacterSize(80);
    gameOverText.setFillColor(sf::Color::White);
    gameOverText.setOutlineColor(sf::Color::Black);
    gameOverText.setOutlineThickness(4.f);
    sf::FloatRect boundsGO = gameOverText.getLocalBounds();
    gameOverText.setOrigin(boundsGO.width / 2.f, boundsGO.height / 2.f);
    gameOverText.setPosition(window.getSize().x / 2.f, window.getSize().y / 2.f - 40.f);

    salirText.setFont(hudFont);
    salirText.setString("ESC para salir");
    salirText.setCharacterSize(24);
    salirText.setFillColor(sf::Color::White);
    sf::FloatRect boundsSalir = salirText.getLocalBounds();
    salirText.setOrigin(boundsSalir.width / 2.f, boundsSalir.height / 2.f);
    salirText.setPosition(window.getSize().x / 2.f, window.getSize().y / 2.f + 40.f);

    bossText.setFont(hudFont);
    bossText.setString("¡UN BOSS HA APARECIDO!");
    bossText.setCharacterSize(24);
    bossText.setFillColor(sf::Color::White);
    bossText.setOutlineColor(sf::Color::Black);
    bossText.setOutlineThickness(3.f);
    sf::FloatRect boundsBoss = bossText.getLocalBounds();
    bossText.setOrigin(boundsBoss.width / 2.f, boundsBoss.height / 2.f);
    bossText.setPosition(window.getSize().x / 2.f, window.getSize().y / 2.f - 150.f);
}

Personaje* Gameplay::getPersonaje() const {
        return personaje;
}

Gameplay::~Gameplay()
{
    delete personaje;
    delete collisionManager;
    delete hud;
}

int Gameplay::run()
{
    sf::Clock clock;
    tiempoPartida.restart(); // Reinicia la duración de la partida
    pauseMenu.resetReturnToMainMenu();
    registroGuardado = false;
    animacionMuerteTerminada = false;

    soundManager.setMenuMusicEnabled(false);
    soundManager.setGameplayMusicEnabled(true);
    window.setView(view);

    while (window.isOpen())
    {
        float deltaTime = clock.restart().asSeconds();
        handleEvents();

        if (pauseMenu.shouldReturnToMainMenu())
        {
            soundManager.setGameplayMusicEnabled(false);
            soundManager.setMenuMusicEnabled(true);
            return 2; // Volver al menú por pausa
        }

        if (!pauseMenu.isPaused())
        {
            update(deltaTime);
        }

        render();


    }

    return -1; // Cierre de ventana u otra condición externa
}

void Gameplay::handleEvents()
{
    sf::Event event;
    while (window.pollEvent(event))
    {
        if (event.type == sf::Event::Closed)
        {
            if (!registroGuardado && personaje && !nombreJugador.empty()) {
                RegistroRanking reg;
                reg.setDatos(nombreJugador, personaje, getDuracionPartida());
                archivo.agregarRegistro(reg);
                registroGuardado = true;
            }


            window.close();
        }

        if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)
        {
            if (personaje->estaMuerto() && animacionMuerteTerminada)
                pauseMenu.setReturnToMainMenu();

            if (!registroGuardado && personaje && !nombreJugador.empty()) {
                RegistroRanking reg;
                reg.setDatos(nombreJugador, personaje, getDuracionPartida());
                archivo.agregarRegistro(reg);
                registroGuardado = true;
            }

        }

        pauseMenu.processEvent(event);
    }
}


void Gameplay::update(float deltaTime)
{
    if (personaje->getVida() == 0 && !seReprodujoSonidoMuerte)
    {
        soundManager.playPjKillSoundEffect(*personaje);
        seReprodujoSonidoMuerte = true;
    }

    if (!personaje->estaMuerto())
    {
        chunkManager.updateChunksAround(personaje->getPosition());
        personaje->update(deltaTime, view);
        entityManager.update(deltaTime, view);
        collisionManager->checkCollisions();
        collisionManager->ColisionesEntreEnemigos();

        if (relojPocion.getElapsedTime().asSeconds() >= intervaloPocion)
        {
            sf::Vector2f offset(rand() % 120 - 60.f, rand() % 120 - 60.f);
            sf::Vector2f spawnPos = personaje->getPosition() + offset;
            entityManager.spawnPotion(pocionTexture, spawnPos);
            relojPocion.restart();
        }

        if (!bossSpawneado && relojBoss.getElapsedTime().asSeconds() >= tiempoAparicionBoss)
        {
            sf::Vector2f posBoss = personaje->getPosition() + sf::Vector2f(300.f, -100.f);
            entityManager.spawnBoss(bossTexture, posBoss);
            bossSpawneado = true;
            mostrarBossTexto = true;
            relojBossTexto.restart();
        }

        if (relojEnemyWave.getElapsedTime().asSeconds() >= tiempoEntreWaves)
        {
            sf::Vector2f posWave = personaje->getPosition();
            entityManager.spawnEnemyWave(enemigosPorWave, posWave, 2000.f, 350.f);

            if (personaje->getNivel() > 1)
            {
                enemigosPorWave += 10;
            }

            relojEnemyWave.restart();
        }

        hud->update(deltaTime, tiempoPartida.getElapsedTime());

        auto& armaPJ = personaje->getArma();
        armaPJ.setEntityManager(&entityManager);

        float movimientoVertical = std::sin(tiempoPartida.getElapsedTime().asSeconds() * 3.f) * 4.f;
        sf::Vector2f offsetArma(30.f, movimientoVertical);
        sf::Vector2f centro = personaje->getPosition();
        armaPJ.setPosicion(centro + offsetArma);

        std::vector<sf::Vector2f> enemigos = entityManager.getEnemyPositions();
        if (!enemigos.empty())
        {
            sf::Vector2f dir = armaPJ.direccionHaciaMasCercano(centro, enemigos);
            armaPJ.apuntarHacia(centro + dir * 40.f);
            armaPJ.disparar(armaPJ.getPuntaDelArma(), dir);
        }

        view.setCenter(centro);
    }
    else if (!animacionMuerteTerminada)
    {
        personaje->update(deltaTime, view);

        if (personaje->getCurrentFrame() >= personaje->getFrameInicioMuerte() + 4)
        {
            animacionMuerteTerminada = true;

            if (!registroGuardado && personaje && !nombreJugador.empty())
            {
                RegistroRanking reg;
                reg.setDatos(nombreJugador, personaje, getDuracionPartida());
                archivo.agregarRegistro(reg);
                registroGuardado = true;
            }

        }
    }
}


void Gameplay::render()
{
    window.clear();
    window.setView(view);

    window.draw(chunkManager);
    personaje->getArma().render(window);
    window.draw(*personaje);
    entityManager.render(window);

    sf::Font fuenteJugador;
    if (fuenteJugador.loadFromFile("Assets/Fonts/Retro.ttf"))
    {
        sf::Text texto(nombreJugador, fuenteJugador, 22);
        texto.setFillColor(sf::Color::White);
        texto.setOutlineColor(sf::Color::Black);
        texto.setOutlineThickness(2.f);

        sf::FloatRect bounds = texto.getLocalBounds();
        texto.setOrigin(bounds.width / 2.f, bounds.height / 2.f);
        texto.setPosition(view.getCenter().x, view.getCenter().y - view.getSize().y / 2.f + 28.f);

        window.draw(texto);
    }
    window.setView(window.getDefaultView());
    hud->render(window);
    pauseMenu.render();

    if (mostrarBossTexto && relojBossTexto.getElapsedTime().asSeconds() < duracionBossTexto)
    {
        window.draw(bossText);
    }
    else
    {
        mostrarBossTexto = false;
    }

    if (personaje->estaMuerto() && animacionMuerteTerminada)
    {
        window.draw(gameOverText);
        window.draw(salirText);
    }

    window.display();
}


