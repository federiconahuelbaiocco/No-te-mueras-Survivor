#pragma once
#include <SFML/Audio.hpp>
#include <string>

class Personaje;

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

    sf::Sound selectSound;

    sf::SoundBuffer muerteBuffer;
    sf::Sound muerteSound;

    sf::SoundBuffer gemaBuffer;
    sf::Sound gemaSound;

    sf::SoundBuffer pocionBuffer;
    sf::Sound pocionSound;

    sf::SoundBuffer contactoBossBuffer;
    sf::Sound contactoBossSound;

    sf::SoundBuffer contactoBuffer;
    sf::Sound contactoSound;

    sf::SoundBuffer disparoBuffer;
    sf::Sound disparoSound;

    bool soundEffectsEnabled = true;
};
