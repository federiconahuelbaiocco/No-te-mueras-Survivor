#include "PauseMenu.h"
#include "RegistroRanking.h"
#include "Archivo.h"
#include "iostream"

PauseMenu::PauseMenu(sf::RenderWindow& win, SoundManager& soundManager)
    : window(win), soundManager(soundManager), menuOpen(false), soundOn(true), musicOn(true)
{
    if (!buttonsTexture.loadFromFile("Assets/Menus/MenuIcons/IconsButtons.png"))
        throw std::runtime_error("No se pudo cargar IconsButtons.png");

    if (!font.loadFromFile("Assets/Fonts/Retro.ttf"))
        throw std::runtime_error("No se pudo cargar la fuente para los textos.");

    iconW = 100;
    iconH = 100;

    musicaOffRect   = {0 * iconW, 0, iconW, iconH};
    musicaOnRect    = {1 * iconW, 0, iconW, iconH};
    menuOpenRect    = {2 * iconW, 0, iconW, iconH};
    menuClosedRect  = {3 * iconW, 0, iconW, iconH};
    resumeRect      = {4 * iconW, 0, iconW, iconH};
    returnRect      = {5 * iconW, 0, iconW, iconH};
    sonidoOffRect   = {6 * iconW, 0, iconW, iconH};
    sonidoOnRect    = {7 * iconW, 0, iconW, iconH};

    btnMenu.setTexture(buttonsTexture);
    btnSound.setTexture(buttonsTexture);
    btnMusic.setTexture(buttonsTexture);
    btnMainMenu.setTexture(buttonsTexture);
    btnResume.setTexture(buttonsTexture);

    updateIcons();
    btnMenu.setPosition(window.getSize().x - iconW - 20.f, 20.f);
}

void PauseMenu::updateIcons()
{
    btnSound.setTextureRect(soundOn ? sonidoOnRect : sonidoOffRect);
    btnMusic.setTextureRect(musicOn ? musicaOnRect : musicaOffRect);
    btnMenu.setTextureRect(menuOpen ? menuOpenRect : menuClosedRect);
    btnMainMenu.setTextureRect(returnRect);
    btnResume.setTextureRect(resumeRect);

    float scale = 0.7f;
    btnSound.setScale(scale, scale);
    btnMusic.setScale(scale, scale);
    btnMainMenu.setScale(scale, scale);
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
            soundManager.playSoundEffect("select");
            updateIcons();

            returnToMainMenu = true;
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
        const float totalWidth = 4 * iconW * 0.7f + 3 * spacing;
        const float startX = (window.getSize().x - totalWidth) / 2.f;
        const float posY = window.getSize().y / 2.f - iconH * 0.35f;

        btnResume.setPosition(startX + 0 * (iconW * 0.7f + spacing), posY);
        btnSound.setPosition(startX + 1 * (iconW * 0.7f + spacing), posY);
        btnMusic.setPosition(startX + 2 * (iconW * 0.7f + spacing), posY);
        btnMainMenu.setPosition(startX + 3 * (iconW * 0.7f + spacing), posY);

        window.draw(btnResume);
        window.draw(btnSound);
        window.draw(btnMusic);
        window.draw(btnMainMenu);
    }

    window.setView(originalView);
}

bool PauseMenu::isPaused() const {
    return menuOpen;
}

bool PauseMenu::isMusicEnabled() const {
    return musicOn;
}

bool PauseMenu::isSoundEnabled() const {
    return soundOn;
}

bool PauseMenu::shouldReturnToMainMenu() const {
    return returnToMainMenu;
}

void PauseMenu::resetReturnToMainMenu() {
    returnToMainMenu = false;
}

void PauseMenu::setReturnToMainMenu() {
    returnToMainMenu = true;

}
