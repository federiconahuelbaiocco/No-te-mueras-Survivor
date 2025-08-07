#include "SoundManager.h"
#include "Personaje.h"
#include <stdexcept>
#include <iostream>


SoundManager::SoundManager() {
    // M�sica del men�
    if (!menuMusic.openFromFile("Assets/Sound-Music/Music/mix2.ogg")) {
        throw std::runtime_error("No se pudo cargar la m�sica del men�.");
    }
    menuMusic.setLoop(true);

    // Sonido de selecci�n (Enter)
    if (!buttonClickBuffer.loadFromFile("Assets/Sound-Music/Sounds/select.wav")) {
        throw std::runtime_error("No se pudo cargar select.wav.");
    }
    buttonClick.setBuffer(buttonClickBuffer);
    selectSound = buttonClick;  //  opcional si quer�s compartirlo

    // Sonido de navegaci�n (W/S)
    if (!navigateBuffer.loadFromFile("Assets/Sound-Music/Sounds/selectMove.wav")) {
        throw std::runtime_error("No se pudo cargar selectMove.wav.");
    }
    navigateSound.setBuffer(navigateBuffer);
    if (!gameplayMusic.openFromFile("Assets/Sound-Music/Music/musica2.ogg")) {
    throw std::runtime_error("No se pudo cargar la m�sica del juego.");
    }
    gameplayMusic.setLoop(true);

    //Sonido muerte del personaje
    if (!muerteBuffer.loadFromFile("Assets/Sound-Music/Sounds/muerto.wav")) {
    throw std::runtime_error("No se pudo cargar el sonido de muerte.");
    }
    muerteSound.setBuffer(muerteBuffer);

    //Sonido Gema Experiencia
    if (!gemaBuffer.loadFromFile("Assets/Sound-Music/Sounds/JuntaGema.wav")) {
    throw std::runtime_error("No se pudo cargar el sonido de Gema.");
    }
    gemaSound.setBuffer(gemaBuffer);

    //Sonido Posion de vida
    if (!pocionBuffer.loadFromFile("Assets/Sound-Music/Sounds/JuntaPosionVida.wav")) {
    throw std::runtime_error("No se pudo cargar el sonido de Posion de vida.");
    }
    pocionSound.setBuffer(pocionBuffer);

     //Sonido Contacto Danio Boss
    if (!contactoBossBuffer.loadFromFile("Assets/Sound-Music/Sounds/ContactoDanioBoss.wav")) {
    throw std::runtime_error("No se pudo cargar el sonido de Danio Boss.");
    }
    contactoBossSound.setBuffer(contactoBossBuffer);

     //Sonido Contacto Danio
    if (!contactoBuffer.loadFromFile("Assets/Sound-Music/Sounds/ContactoDanio1.wav")) {
    throw std::runtime_error("No se pudo cargar el sonido de Danio.");
    }
    contactoSound.setBuffer(contactoBuffer);

    //Sonido Disparo
    if (!disparoBuffer.loadFromFile("Assets/Sound-Music/Sounds/Disparo.wav")) {
    throw std::runtime_error("No se pudo cargar el sonido de Gema.");
    }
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
    if (!soundEffectsEnabled) return;  // Evita reproducir sonidos si est�n desactivados

    if (soundName == "navigate") {
        navigateSound.play();
    } else if (soundName == "select") {
        selectSound.play();
    }
}

void SoundManager::setSoundEffectsEnabled(bool enabled) {
    soundEffectsEnabled = enabled;  // Cambia el estado de los efectos de sonido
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

 //Para el sonido de kill
/*void SoundManager::playPjKillSoundEffect(const Personaje& personaje) {
    if (personaje.getVida() == 0 && soundEffectsEnabled) {
        sf::SoundBuffer buffer;
        if (!buffer.loadFromFile("Assets/Sound-Music/Sounds/muerto.wav")) {
            throw std::runtime_error("No se pudo cargar el sonido de muerte del personaje.");
        }

        sf::Sound muerteSound;
        muerteSound.setBuffer(buffer);
        muerteSound.play();

        // Nota: el sonido podría detenerse inmediatamente si el objeto `muerteSound` se destruye.
        // Para evitarlo, tenés que almacenar `muerteSound` como atributo de clase (como hiciste con otros).
    }
} */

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
    if (soundEffectsEnabled) {
        // std::cout << "Sonido de pocion reproducido\n";
        pocionSound.play();
    }
}

void SoundManager::playContactoDanioBossSoundEffect() {
    if (soundEffectsEnabled) {
       // std::cout << "Sonido de Danio Boss reproducido\n";
        contactoBossSound.play();
    }
}

void SoundManager::playContactoDanioSoundEffect() {
    if (soundEffectsEnabled) {
        // std::cout << "Sonido de Danio Boss reproducido\n";
        contactoSound.play();
    }
}

void SoundManager::playDisparoSoundEffect() {
    if (soundEffectsEnabled) {
       // std::cout << "Sonido de Disparo reproducido\n";
        disparoSound.play();
    }
}
