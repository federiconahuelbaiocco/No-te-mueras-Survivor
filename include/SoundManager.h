#pragma once
//#include "Personaje.h"
#include <SFML/Audio.hpp>
#include <string>

class Personaje;  // ✅ Forward declaration


class SoundManager
{
public:
    SoundManager();
    void playMenuMusic();
    void stopMenuMusic();
    void playSoundEffect(const std::string& soundName);
    void setSoundEffectsEnabled(bool enabled);
    void setMenuMusicEnabled(bool enabled);
    void playGameplayMusic();
    void stopGameplayMusic();
    void setGameplayMusicEnabled(bool enabled);
    void playPjKillSoundEffect(const Personaje& personaje);
    void playGemaDeExperienciaSoundEffect();
    void playPocionDeVidaSoundEffect();
    void playContactoDanioSoundEffect();
    void playContactoDanioBossSoundEffect();
    void playDisparoSoundEffect();

private:
    sf::Music menuMusic;
    sf::Music gameplayMusic;
    sf::SoundBuffer buttonClickBuffer;
    sf::Sound buttonClick;
    sf::SoundBuffer navigateBuffer;
    sf::Sound navigateSound;
    sf::SoundBuffer selectBuffer;
    sf::Sound selectSound;
    sf::SoundBuffer muerteBuffer;   // NUEVO
    sf::Sound muerteSound;         // NUEVO
    sf::SoundBuffer gemaBuffer;   // NUEVO
    sf::Sound gemaSound;         // NUEVO
    sf::SoundBuffer pocionBuffer;   // NUEVO
    sf::Sound pocionSound;         // NUEVO
    sf::SoundBuffer contactoBossBuffer;   // NUEVO
    sf::Sound contactoBossSound;   // NUEVO
     sf::SoundBuffer contactoBuffer;   // NUEVO
    sf::Sound contactoSound;   // NUEVO
    sf::SoundBuffer disparoBuffer;   // NUEVO
    sf::Sound disparoSound;   // NUEVO

    bool soundEffectsEnabled = true;

};

/*
#pragma once
#include <SFML/Audio.hpp>
#include <string>

class SoundManager
{
public:
    SoundManager();
    void playMenuMusic();
    void stopMenuMusic();
    void playSoundEffect(const std::string& soundName);
    void setSoundEffectsEnabled(bool enabled);
    void setMenuMusicEnabled(bool enabled);
    void playGameplayMusic();
    void stopGameplayMusic();
    void setGameplayMusicEnabled(bool enabled);


private:
    sf::Music menuMusic;
    sf::Music gameplayMusic;
    sf::SoundBuffer buttonClickBuffer;
    sf::Sound buttonClick;
    sf::SoundBuffer navigateBuffer;
    sf::Sound navigateSound;
    sf::SoundBuffer selectBuffer;
    sf::Sound selectSound;

    bool soundEffectsEnabled = true;

};
*/
