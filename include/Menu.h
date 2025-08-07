#pragma once
#include <SFML/Graphics.hpp>
#include "SoundManager.h"
#include "iostream"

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
    void scaleButtons(float scaleFactor);
    void pedirNombre();

    sf::RenderWindow& window;
    SoundManager& soundManager;

    sf::Texture backgroundTexture;
    sf::Texture buttonTexture2;
    sf::Texture buttonTexture1;
    sf::Texture creditosTexture;
    std::string nombreJugador;

    sf::Sprite background;
    sf::Sprite buttons[6];          // Play, Continue,load game Ranking, Options, Exit
    sf::Sprite optionButtons[4];    // Music, Sound, Créditos, Back
    sf::Sprite creditosButtons[3];  // Desarrollador, Música, Agradecimientos

    int selectedIndex = 0;
    int creditosIndex = 0;
    int estadoFinal = 0;

    bool hayPartidaEnPausa = false;
    bool musicEnabled = true;
    bool soundEnabled = true;

    enum MenuState { MAIN_MENU, OPTIONS_MENU, CREDITOS_MENU, CONTINUE_MENU };
    MenuState menuState = MAIN_MENU;
    sf::Text continueText[3];   // textos de slot 1–3
    int continueIndex = 0;      // selección en CONTINUE_MENU
    void loadContinueMenu();
    sf::Font menuFont;

};
