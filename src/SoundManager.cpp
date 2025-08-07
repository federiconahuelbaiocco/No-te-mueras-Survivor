#include "SoundManager.h"
#include "Personaje.h"
#include <stdexcept>
#include <iostream>


SoundManager::SoundManager() {
    // Música del menú
    if (!menuMusic.openFromFile("Assets/Sound-Music/Music/mix2.ogg"))
        throw std::runtime_error("No se pudo cargar la música del menú.");
    menuMusic.setLoop(true);

    // Sonido de selección (Enter)
    if (!buttonClickBuffer.loadFromFile("Assets/Sound-Music/Sounds/select.wav"))
        throw std::runtime_error("No se pudo cargar select.wav.");
    buttonClick.setBuffer(buttonClickBuffer);
    selectSound = buttonClick;

    // Sonido de navegación (W/S)
    if (!navigateBuffer.loadFromFile("Assets/Sound-Music/Sounds/selectMove.wav"))
        throw std::runtime_error("No se pudo cargar selectMove.wav.");
    navigateSound.setBuffer(navigateBuffer);

    // Música de gameplay
    if (!gameplayMusic.openFromFile("Assets/Sound-Music/Music/musica2.ogg"))
        throw std::runtime_error("No se pudo cargar la música del juego.");
    gameplayMusic.setLoop(true);

    // Sonido de muerte
    if (!muerteBuffer.loadFromFile("Assets/Sound-Music/Sounds/muerto.wav"))
        throw std::runtime_error("No se pudo cargar el sonido de muerte.");
    muerteSound.setBuffer(muerteBuffer);

    // Sonido de gema
    if (!gemaBuffer.loadFromFile("Assets/Sound-Music/Sounds/JuntaGema.wav"))
        throw std::runtime_error("No se pudo cargar el sonido de Gema.");
    gemaSound.setBuffer(gemaBuffer);

    // Sonido de poción de vida
    if (!pocionBuffer.loadFromFile("Assets/Sound-Music/Sounds/JuntaPosionVida.wav"))
        throw std::runtime_error("No se pudo cargar el sonido de Poción de vida.");
    pocionSound.setBuffer(pocionBuffer);

    // Sonido de daño del boss
    if (!contactoBossBuffer.loadFromFile("Assets/Sound-Music/Sounds/ContactoDanioBoss.wav"))
        throw std::runtime_error("No se pudo cargar el sonido de Daño Boss.");
    contactoBossSound.setBuffer(contactoBossBuffer);

    // Sonido de contacto común
    if (!contactoBuffer.loadFromFile("Assets/Sound-Music/Sounds/ContactoDanio1.wav"))
        throw std::runtime_error("No se pudo cargar el sonido de Daño.");
    contactoSound.setBuffer(contactoBuffer);

    // Sonido de disparo
    if (!disparoBuffer.loadFromFile("Assets/Sound-Music/Sounds/Disparo.wav"))
        throw std::runtime_error("No se pudo cargar el sonido de Disparo.");
    disparoSound.setBuffer(disparoBuffer);
}

void SoundManager::playMenuMusic() {
    if (menuMusic.getStatus() != sf::Music::Playing) {
        menuMusic.play();
    }
}

void SoundManager::stopMenuMusic() {
    menuMusic.stop();
}

void SoundManager::playSoundEffect(const std::string& soundName) {
    if (!soundEffectsEnabled) return;

    if (soundName == "navigate")
        navigateSound.play();
    else if (soundName == "select")
        selectSound.play();
}

void SoundManager::setSoundEffectsEnabled(bool enabled) {
    soundEffectsEnabled = enabled;
}

void SoundManager::setMenuMusicEnabled(bool enabled) {
    if (enabled) {
        if (menuMusic.getStatus() != sf::SoundSource::Playing)
            menuMusic.play();
    } else {
        if (menuMusic.getStatus() == sf::SoundSource::Playing)
            menuMusic.stop();
    }
}

void SoundManager::playGameplayMusic() {
    if (gameplayMusic.getStatus() != sf::Music::Playing)
        gameplayMusic.play();
}

void SoundManager::stopGameplayMusic() {
    if (gameplayMusic.getStatus() != sf::Music::Stopped)
        gameplayMusic.stop();
}

void SoundManager::setGameplayMusicEnabled(bool enabled) {
    if (enabled) {
        if (gameplayMusic.getStatus() != sf::Music::Playing)
            gameplayMusic.play();
    } else {
        if (gameplayMusic.getStatus() == sf::Music::Playing)
            gameplayMusic.pause();
    }
}

void SoundManager::playPjKillSoundEffect(const Personaje& personaje) {
    if (personaje.getVida() == 0 && soundEffectsEnabled) {

        muerteSound.play();
    }
}

void SoundManager::playGemaDeExperienciaSoundEffect() {
    if (soundEffectsEnabled) {

        gemaSound.play();
    }
}

void SoundManager::playPocionDeVidaSoundEffect() {
    if (soundEffectsEnabled)
        pocionSound.play();
}

void SoundManager::playContactoDanioBossSoundEffect() {
    if (soundEffectsEnabled)
        contactoBossSound.play();
}

void SoundManager::playContactoDanioSoundEffect() {
    if (soundEffectsEnabled)
        contactoSound.play();
}

void SoundManager::playDisparoSoundEffect() {
    if (soundEffectsEnabled)
        disparoSound.play();
}
