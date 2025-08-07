#pragma once
#include <SFML/Graphics.hpp>
#include "SoundManager.h"

class PauseMenu {
public:
    PauseMenu(sf::RenderWindow& win, SoundManager& soundManager);

    void processEvent(const sf::Event& event);
    void render();
    void resetReturnToMainMenu();

    bool isPaused() const;
    bool isMusicEnabled() const;
    bool isSoundEnabled() const;
    bool shouldReturnToMainMenu() const;
    void setReturnToMainMenu();
    void updateIcons();

private:
    sf::RenderWindow& window;
    SoundManager& soundManager;

    // Texturas
    sf::Texture buttonsTexture;
    sf::Texture confirmButtonsTexture;

    // Botones activos
    sf::Sprite btnMenu;
    sf::Sprite btnSound;
    sf::Sprite btnMusic;
    sf::Sprite btnMainMenu;
    sf::Sprite btnResume;

    sf::Sprite btnConfirmYes;
    sf::Sprite btnConfirmNo;
    sf::Sprite btnCancelar;
    sf::Sprite iconoAlerta;

    // Textos
    sf::Font font;
    sf::Text textoConfirmacion;

    // Estados
    int iconW, iconH;
    bool menuOpen;
    bool soundOn;
    bool musicOn;
    bool returnToMainMenu = false;

    // Recortes del spritesheet
    sf::IntRect sonidoOnRect, sonidoOffRect;
    sf::IntRect musicaOnRect, musicaOffRect;
    sf::IntRect menuClosedRect, menuOpenRect;
    sf::IntRect returnRect, resumeRect;
};
