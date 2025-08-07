#include "PauseMenu.h"
#include <stdexcept>
#include <iostream>

PauseMenu::PauseMenu(sf::RenderWindow& win, SoundManager& soundManager)
    : window(win), soundManager(soundManager), menuOpen(false), soundOn(true), musicOn(true)
{
    if (!buttonsTexture.loadFromFile("Assets/Menus/MenuIcons/IconsButtons.png"))
        throw std::runtime_error("No se pudo cargar IconsButtons.png");

    if (!confirmButtonsTexture.loadFromFile("Assets/Menus/MenuIcons/IconsButtons2.png"))
        throw std::runtime_error("No se pudo cargar IconsButtons2.png");

    if (!font.loadFromFile("Assets/Fonts/Retro.ttf"))
        throw std::runtime_error("No se pudo cargar la fuente para los textos.");

    iconW = 100;
    iconH = 100;

    // Rectángulos de botones principales
    musicaOffRect   = {0 * iconW, 0, iconW, iconH};
    musicaOnRect    = {1 * iconW, 0, iconW, iconH};
    menuOpenRect    = {2 * iconW, 0, iconW, iconH};
    menuClosedRect  = {3 * iconW, 0, iconW, iconH};
    resumeRect      = {4 * iconW, 0, iconW, iconH};
    returnRect      = {5 * iconW, 0, iconW, iconH};
    sonidoOffRect   = {6 * iconW, 0, iconW, iconH};
    sonidoOnRect    = {7 * iconW, 0, iconW, iconH};
    saveGameRect    = {8 * iconW, 0, iconW, iconH};

    // Botones principales
    btnMenu.setTexture(buttonsTexture);
    btnSound.setTexture(buttonsTexture);
    btnMusic.setTexture(buttonsTexture);
    btnMainMenu.setTexture(buttonsTexture);
    btnSave.setTexture(buttonsTexture);
    btnResume.setTexture(buttonsTexture);
    btnSlot1.setTexture(buttonsTexture);
    btnSlot2.setTexture(buttonsTexture);
    btnSlot3.setTexture(buttonsTexture);

    // Botones de confirmación y alerta desde IconsButtons2.png
    btnConfirmYes.setTexture(confirmButtonsTexture);
    btnConfirmNo.setTexture(confirmButtonsTexture);
    iconoAlerta.setTexture(confirmButtonsTexture);

    btnCancelar.setTexture(buttonsTexture);
    btnCancelar.setTextureRect(returnRect);
    btnCancelar.setScale(0.6f, 0.6f);

    // Rectángulos de confirmación
    btnConfirmNo.setTextureRect({0 * 100, 0, 100, 100});
    btnConfirmYes.setTextureRect({1 * 100, 0, 100, 100});
    iconoAlerta.setTextureRect({2 * 100, 0, 100, 100});

    // Rectángulos de los botones de slots
    btnSlot1.setTextureRect(saveGameRect);
    btnSlot2.setTextureRect(saveGameRect);
    btnSlot3.setTextureRect(saveGameRect);

    // Escalas
    btnSlot1.setScale(0.6f, 0.6f);
    btnSlot2.setScale(0.6f, 0.6f);
    btnSlot3.setScale(0.6f, 0.6f);
    btnConfirmYes.setScale(0.5f, 0.5f);
    btnConfirmNo.setScale(0.5f, 0.5f);
    iconoAlerta.setScale(0.5f, 0.5f);

    // Configuración de textos
    textoConfirmacion.setFont(font);
    textoConfirmacion.setCharacterSize(20);
    textoConfirmacion.setFillColor(sf::Color::White);
    textoConfirmacion.setOutlineColor(sf::Color::Black);
    textoConfirmacion.setOutlineThickness(2.f);

    textoSlot1 = textoSlot2 = textoSlot3 = textoConfirmacion;

    updateIcons();
    btnMenu.setPosition(window.getSize().x - iconW - 20.f, 20.f);
}

void PauseMenu::updateIcons()
{
    btnSound.setTextureRect(soundOn ? sonidoOnRect : sonidoOffRect);
    btnMusic.setTextureRect(musicOn ? musicaOnRect : musicaOffRect);
    btnMenu.setTextureRect(menuOpen ? menuOpenRect : menuClosedRect);
    btnMainMenu.setTextureRect(returnRect);
    btnSave.setTextureRect(saveGameRect);
    btnResume.setTextureRect(resumeRect);

    float scale = 0.7f;
    btnSound.setScale(scale, scale);
    btnMusic.setScale(scale, scale);
    btnMainMenu.setScale(scale, scale);
    btnSave.setScale(scale, scale);
    btnResume.setScale(scale, scale);
}

void PauseMenu::processEvent(const sf::Event& event)
{
    sf::View originalView = window.getView();
    window.setView(window.getDefaultView());
    sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));
    window.setView(originalView);

    if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
    {
        if (menuOpen && choosingSaveSlot && !confirmandoSobrescritura) {
            if (btnSlot1.getGlobalBounds().contains(mouse)) slotSeleccionado = 1;
            else if (btnSlot2.getGlobalBounds().contains(mouse)) slotSeleccionado = 2;
            else if (btnSlot3.getGlobalBounds().contains(mouse)) slotSeleccionado = 3;

            if (slotSeleccionado > 0) {
                if (SaveSystem::existePartida(slotSeleccionado)) {
                    confirmandoSobrescritura = true;
                } else {
                    SaveSystem::guardarPartida(currentSaveData, slotSeleccionado);
                    soundManager.playSoundEffect("select");
                    choosingSaveSlot = false;
                }
            }

            // Botón cancelar
            if (btnCancelar.getGlobalBounds().contains(mouse)) {
                choosingSaveSlot = false;
                soundManager.playSoundEffect("select");
            }

            return;
        }

        if (menuOpen && confirmandoSobrescritura) {
            if (btnConfirmYes.getGlobalBounds().contains(mouse)) {
                SaveSystem::guardarPartida(currentSaveData, slotSeleccionado);
                soundManager.playSoundEffect("select");
                choosingSaveSlot = false;
                confirmandoSobrescritura = false;
                slotSeleccionado = 0;
            } else if (btnConfirmNo.getGlobalBounds().contains(mouse)) {
                confirmandoSobrescritura = false;
                slotSeleccionado = 0;
            }
            return;
        }

        if (btnMenu.getGlobalBounds().contains(mouse)) {
            menuOpen = !menuOpen;
            updateIcons();
        }
        else if (menuOpen && btnSound.getGlobalBounds().contains(mouse)) {
            soundOn = !soundOn;
            soundManager.setSoundEffectsEnabled(soundOn);
            soundManager.playSoundEffect("select");
            updateIcons();
        }
        else if (menuOpen && btnMusic.getGlobalBounds().contains(mouse)) {
            musicOn = !musicOn;
            soundManager.setGameplayMusicEnabled(musicOn);
            soundManager.playSoundEffect("select");
            updateIcons();
        }
        else if (menuOpen && btnMainMenu.getGlobalBounds().contains(mouse)) {
            returnToMainMenu = true;
            soundManager.playSoundEffect("select");
            updateIcons();
        }
        else if (menuOpen && btnSave.getGlobalBounds().contains(mouse)) {
            choosingSaveSlot = true;
            soundManager.playSoundEffect("select");
        }
        else if (menuOpen && btnResume.getGlobalBounds().contains(mouse)) {
            menuOpen = false;
            soundManager.playSoundEffect("select");
        }
    }

    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::P) {
        menuOpen = !menuOpen;
        updateIcons();
    }
}

void PauseMenu::render()
{
    sf::View originalView = window.getView();
    window.setView(window.getDefaultView());

    window.draw(btnMenu);

    if (menuOpen)
    {
        const float spacing = iconW * 0.4f;
        const float totalWidth = 5 * iconW * 0.7f + 4 * spacing;
        const float startX = (window.getSize().x - totalWidth) / 2.f;
        const float posY = window.getSize().y / 2.f - iconH * 0.35f;

        btnResume.setPosition(startX + 0 * (iconW * 0.7f + spacing), posY);
        btnSound.setPosition(startX + 1 * (iconW * 0.7f + spacing), posY);
        btnMusic.setPosition(startX + 2 * (iconW * 0.7f + spacing), posY);
        btnSave.setPosition(startX + 3 * (iconW * 0.7f + spacing), posY);
        btnMainMenu.setPosition(startX + 4 * (iconW * 0.7f + spacing), posY);

        window.draw(btnResume);
        window.draw(btnSound);
        window.draw(btnMusic);
        window.draw(btnSave);
        window.draw(btnMainMenu);
    }

    if (choosingSaveSlot && !confirmandoSobrescritura) {
        const float centerX = window.getSize().x / 2.f;
        const float centerY = window.getSize().y / 2.f + 100.f;

        btnSlot1.setPosition(centerX - 250, centerY);
        btnSlot2.setPosition(centerX, centerY);
        btnSlot3.setPosition(centerX + 250, centerY);

        std::string nombre1 = SaveSystem::obtenerNombreJugador(1);
        std::string nombre2 = SaveSystem::obtenerNombreJugador(2);
        std::string nombre3 = SaveSystem::obtenerNombreJugador(3);

        textoSlot1.setString(nombre1.empty() ? "Slot 1" : nombre1);
        textoSlot2.setString(nombre2.empty() ? "Slot 2" : nombre2);
        textoSlot3.setString(nombre3.empty() ? "Slot 3" : nombre3);

        sf::FloatRect bounds1 = textoSlot1.getLocalBounds();
        sf::FloatRect bounds2 = textoSlot2.getLocalBounds();
        sf::FloatRect bounds3 = textoSlot3.getLocalBounds();

        textoSlot1.setOrigin(bounds1.width / 2.f, bounds1.height / 2.f);
        textoSlot2.setOrigin(bounds2.width / 2.f, bounds2.height / 2.f);
        textoSlot3.setOrigin(bounds3.width / 2.f, bounds3.height / 2.f);

        textoSlot1.setPosition(btnSlot1.getPosition().x + btnSlot1.getGlobalBounds().width / 2.f, btnSlot1.getPosition().y - 30);
        textoSlot2.setPosition(btnSlot2.getPosition().x + btnSlot2.getGlobalBounds().width / 2.f, btnSlot2.getPosition().y - 30);
        textoSlot3.setPosition(btnSlot3.getPosition().x + btnSlot3.getGlobalBounds().width / 2.f, btnSlot3.getPosition().y - 30);

        window.draw(textoSlot1);
        window.draw(textoSlot2);
        window.draw(textoSlot3);
        window.draw(btnSlot1);
        window.draw(btnSlot2);
        window.draw(btnSlot3);

        // Botón cancelar
        btnCancelar.setPosition(centerX - 50, centerY + 100.f);
        window.draw(btnCancelar);
    }

    if (confirmandoSobrescritura) {
        float centerX = window.getSize().x / 2.f;
        float baseY = window.getSize().y / 2.f + 80.f;

        iconoAlerta.setScale(0.8f, 0.8f);
        iconoAlerta.setColor(sf::Color::Yellow);
        iconoAlerta.setPosition(centerX - 50.f, baseY - 50.f);
        window.draw(iconoAlerta);

        textoConfirmacion.setString("¿Sobrescribir Slot " + std::to_string(slotSeleccionado) + "?");
        textoConfirmacion.setCharacterSize(22);
        sf::FloatRect textBounds = textoConfirmacion.getLocalBounds();
        textoConfirmacion.setOrigin(textBounds.width / 2.f, textBounds.height / 2.f);
        textoConfirmacion.setPosition(centerX, baseY + 40.f);
        window.draw(textoConfirmacion);

        btnConfirmYes.setPosition(centerX - 80, baseY + 90.f);
        btnConfirmNo.setPosition(centerX + 20, baseY + 90.f);
        window.draw(btnConfirmYes);
        window.draw(btnConfirmNo);
    }

    window.setView(originalView);
}

bool PauseMenu::isPaused() const
{
    return menuOpen;
}

bool PauseMenu::isMusicEnabled() const
{
    return musicOn;
}

bool PauseMenu::isSoundEnabled() const
{
    return soundOn;
}

bool PauseMenu::shouldReturnToMainMenu() const
{
    return returnToMainMenu;
}

void PauseMenu::resetReturnToMainMenu()
{
    returnToMainMenu = false;
}

void PauseMenu::setReturnToMainMenu()
{
    returnToMainMenu = true;
}

void PauseMenu::setSaveData(const SaveData& data)
{
    currentSaveData = data;
}
