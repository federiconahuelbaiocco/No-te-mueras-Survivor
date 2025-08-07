#pragma once
#include <SFML/Graphics.hpp>
#include "SoundManager.h"
#include "SaveSystem.h"
#include "SaveData.h"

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
    void setSaveData(const SaveData& data);

private:
    sf::RenderWindow& window;
    SoundManager& soundManager;

    // Texturas
    sf::Texture buttonsTexture;
    sf::Texture confirmButtonsTexture;
    sf::Sprite btnMenu, btnSound, btnMusic, btnMainMenu, btnSave, btnResume;
    sf::Sprite btnSlot1, btnSlot2, btnSlot3;
    sf::Sprite btnConfirmYes, btnConfirmNo;
    sf::Sprite btnCancelar;
    sf::Sprite iconoAlerta;

    // Textos
    sf::Font font;
    sf::Text textoConfirmacion;
    sf::Text textoSlot1, textoSlot2, textoSlot3;

    // Estados
    int iconW, iconH;
    bool menuOpen;
    bool soundOn;
    bool musicOn;
    bool returnToMainMenu = false;
    bool choosingSaveSlot = false;
    bool confirmandoSobrescritura = false;
    int slotSeleccionado = 0;

    SaveData currentSaveData;

    // Recortes del spritesheet
    sf::IntRect sonidoOnRect, sonidoOffRect;
    sf::IntRect musicaOnRect, musicaOffRect;
    sf::IntRect menuClosedRect, menuOpenRect;
    sf::IntRect returnRect, saveGameRect, resumeRect;

    void updateIcons();
};
