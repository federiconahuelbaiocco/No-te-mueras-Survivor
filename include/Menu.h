#pragma once
#include <SFML/Graphics.hpp>
#include "SoundManager.h"
#include <iostream>

class Menu {
public:
    Menu(sf::RenderWindow& window, SoundManager& soundManager, bool hayPartidaEnPausa);
    int run();
    std::string getNombreJugador() const { return nombreJugador; }

private:
    void loadMainMenu();
    void loadOptionsMenu();
    void loadCreditosMenu();
    void updateSelection();
    void processEvents();
    void render();
    void pedirNombre();

    sf::RenderWindow& window;
    SoundManager& soundManager;

    sf::Texture backgroundTexture;
    sf::Texture buttonTexture2;
    sf::Texture buttonTexture1;
    sf::Texture creditosTexture;
    sf::Font menuFont;

    std::string nombreJugador;
    bool hayPartidaEnPausa = false;
    int creditosIndex = 0;
    int estadoFinal = 0;


    bool musicEnabled = true;
    bool soundEnabled = true;
    int selectedIndex = 0;
    enum MenuState { MAIN_MENU, OPTIONS_MENU, CREDITOS_MENU };
    MenuState menuState = MAIN_MENU;

    sf::Sprite background;
    sf::Sprite buttons[5];          // Play, Continue, Ranking, Options, Exit
    sf::Sprite optionButtons[4];    // Music, Sound, Créditos, Back
    sf::Sprite creditosButtons[3];  // Desarrollador, Música, Agradecimientos
};
