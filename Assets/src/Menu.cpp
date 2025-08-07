#include "Menu.h"
#include "SoundManager.h"
#include "RegistroRanking.h"
#include "Archivo.h"
#include <SFML/System.hpp>
#include <SFML/Graphics.hpp>

Menu::Menu(sf::RenderWindow& window, SoundManager& soundManager, bool hayPartidaEnPausa)
    : window(window),
      soundManager(soundManager),
      hayPartidaEnPausa(hayPartidaEnPausa),
      selectedIndex(0),
      menuState(MAIN_MENU),
      estadoFinal(0),
      musicEnabled(true),
      soundEnabled(true),
      creditosIndex(0)
{
    if (!menuFont.loadFromFile("Assets/Fonts/Retro.ttf"))
        throw std::runtime_error("No se pudo cargar la fuente del menú");

    if (!buttonTexture1.loadFromFile("Assets/Menus/MainMenu/MenuButtons.png") ||
            !backgroundTexture.loadFromFile("Assets/Menus/MainMenu/MenuBackground.png") ||
            !buttonTexture2.loadFromFile("Assets/Menus/MainMenu/MenuButtons1.png") ||
            !creditosTexture.loadFromFile("Assets/Menus/MainMenu/Creditos.png"))
    {
        throw std::runtime_error("No se pudieron cargar los archivos del menú.");
    }

    // Fondo del menú
    background.setTexture(backgroundTexture);
    background.setOrigin(backgroundTexture.getSize().x / 2.f, backgroundTexture.getSize().y / 2.f);
    background.setPosition(window.getSize().x / 2.f, window.getSize().y / 2.f);
    background.setScale(
        static_cast<float>(window.getSize().x) / backgroundTexture.getSize().x,
        static_cast<float>(window.getSize().y) / backgroundTexture.getSize().y
    );

    // Texturas
    buttonTexture1.setSmooth(true);
    buttonTexture2.setSmooth(true);
    creditosTexture.setSmooth(true);

    int creditosWidth = 905 / 3;
    int creditosHeight = 226;

    for (int i = 0; i < 3; ++i)
    {
        creditosButtons[i].setTexture(creditosTexture);
        creditosButtons[i].setTextureRect(sf::IntRect(i * creditosWidth, 0, creditosWidth, creditosHeight));
        creditosButtons[i].setOrigin(creditosWidth / 2.f, creditosHeight / 2.f);

        float totalWidth = creditosWidth * 3 + 40;
        creditosButtons[i].setPosition(
            window.getSize().x / 2.f - totalWidth / 2.f + i * (creditosWidth + 20),
            window.getSize().y / 2.f
        );
        creditosButtons[i].setScale(1.f, 1.f);
    }

    // Música
    soundManager.setGameplayMusicEnabled(false);
    soundManager.setMenuMusicEnabled(true);

    // Inicia con el menú principal
    loadMainMenu();
}

void Menu::loadMainMenu()
{
    menuState = MAIN_MENU;

    int buttonWidth = 1009 / 5;
    int buttonHeight = 247 / 2;
    float spacing = buttonHeight * 0.75f;
    float totalHeight = spacing * 5;
    float startY = window.getSize().y / 2.f - totalHeight / 2.f;

    for (int i = 0; i < 5; ++i)
    {
        buttons[i].setOrigin(buttonWidth / 2.f, buttonHeight / 2.f);
        buttons[i].setPosition(window.getSize().x / 2.f, startY + i * spacing);
        buttons[i].setScale(0.2f, 0.2f);
        buttons[i].setColor(sf::Color::White);
    }

    buttons[0].setTexture(buttonTexture1);
    buttons[0].setTextureRect(sf::IntRect(1 * buttonWidth + 10, 1 * buttonHeight, buttonWidth - 5, buttonHeight)); // JUGAR

    buttons[1].setTexture(buttonTexture1);
    buttons[1].setTextureRect(sf::IntRect(3 * buttonWidth, 0, buttonWidth - 5, buttonHeight)); // CONTINUAR

    buttons[2].setTexture(buttonTexture1);
    buttons[2].setTextureRect(sf::IntRect(4 * buttonWidth - 5, 0, buttonWidth, buttonHeight)); // RANKING

    buttons[3].setTexture(buttonTexture1);
    buttons[3].setTextureRect(sf::IntRect(3 * buttonWidth, 1 * buttonHeight, buttonWidth - 5, buttonHeight)); // OPCIONES

    buttons[4].setTexture(buttonTexture1);
    buttons[4].setTextureRect(sf::IntRect(1 * buttonWidth + 10, 0, buttonWidth - 5, buttonHeight)); // SALIR

    if (!hayPartidaEnPausa)
        buttons[1].setColor(sf::Color(255, 255, 255, 100)); // Desactiva CONTINUAR si no hay partida

    selectedIndex = 0;
    updateSelection();
}

void Menu::loadOptionsMenu()
{
    menuState = OPTIONS_MENU;

    int buttonWidth = 1009 / 5;
    int buttonHeight = 247 / 2;
    float spacing = buttonHeight * 1.0f;

    for (int i = 0; i < 4; ++i)
    {
        optionButtons[i].setTexture(buttonTexture1);
        optionButtons[i].setOrigin(buttonWidth / 2.f, buttonHeight / 2.f);
        optionButtons[i].setScale(1.f, 1.f);
        optionButtons[i].setColor(sf::Color::White);
        optionButtons[i].setPosition(window.getSize().x / 2.f, window.getSize().y / 2.f - spacing * 1.5f + i * spacing);
    }

    optionButtons[0].setTextureRect(sf::IntRect(0 * buttonWidth, 1 * buttonHeight, buttonWidth + 6, buttonHeight)); // Music
    optionButtons[1].setTextureRect(sf::IntRect(2 * buttonWidth, 0, buttonWidth, buttonHeight));                    // Sound
    optionButtons[2].setTextureRect(sf::IntRect(4 * buttonWidth, 1 * buttonHeight, buttonWidth, buttonHeight));     // Créditos
    optionButtons[3].setTextureRect(sf::IntRect(2 * buttonWidth, 1 * buttonHeight, buttonWidth, buttonHeight));     // Back

    selectedIndex = 0;
    updateSelection();
    sf::sleep(sf::milliseconds(150));
}

int Menu::run()
{
    while (estadoFinal == 0 && window.isOpen())
    {
        processEvents();
        updateSelection();
        render();
    }
    return estadoFinal;
}

void Menu::processEvents()
{
    sf::Event event;
    while (window.pollEvent(event))
    {
        if (event.type == sf::Event::Closed)
        {
            estadoFinal = -1;
            window.close();
            return;
        }

        if (event.type != sf::Event::KeyPressed)
            continue;

        if (menuState == MAIN_MENU || menuState == OPTIONS_MENU)
        {
            int limit = (menuState == MAIN_MENU ? 4 : 3);
            if (event.key.code == sf::Keyboard::W && selectedIndex > 0)
            {
                selectedIndex--;
                if (soundEnabled) soundManager.playSoundEffect("navigate");
            }
            else if (event.key.code == sf::Keyboard::S && selectedIndex < limit)
            {
                selectedIndex++;
                if (soundEnabled) soundManager.playSoundEffect("navigate");
            }
        }

        if (menuState == MAIN_MENU && event.key.code == sf::Keyboard::Enter)
        {
            if (soundEnabled) soundManager.playSoundEffect("select");

            switch (selectedIndex)
            {
                case 0: // Play
                    pedirNombre();
                    estadoFinal = 1;
                    return;

                case 1: // Continue
                    if (hayPartidaEnPausa)
                    {
                        estadoFinal = 2;
                        return;
                    }
                    break;

                case 2: // Ranking
                    estadoFinal = 3;
                    return;

                case 3: // Options
                    loadOptionsMenu();
                    return;

                case 4: // Exit
                    estadoFinal = -1;
                    window.close();
                    return;
            }
        }

        if (menuState == OPTIONS_MENU && event.key.code == sf::Keyboard::Enter)
        {
            if (soundEnabled) soundManager.playSoundEffect("select");

            switch (selectedIndex)
            {
                case 0:
                    musicEnabled = !musicEnabled;
                    soundManager.setMenuMusicEnabled(musicEnabled);
                    break;
                case 1:
                    soundEnabled = !soundEnabled;
                    soundManager.setSoundEffectsEnabled(soundEnabled);
                    break;
                case 2:
                    loadCreditosMenu();
                    return;
                case 3:
                    loadMainMenu();
                    return;
            }
        }

        if (menuState == CREDITOS_MENU)
        {
            if (event.key.code == sf::Keyboard::A && creditosIndex > 0)
            {
                creditosIndex--;
                if (soundEnabled) soundManager.playSoundEffect("navigate");
            }
            else if (event.key.code == sf::Keyboard::D && creditosIndex < 2)
            {
                creditosIndex++;
                if (soundEnabled) soundManager.playSoundEffect("navigate");
            }
            else if (event.key.code == sf::Keyboard::Escape)
            {
                loadOptionsMenu();
                return;
            }
            else if (event.key.code == sf::Keyboard::Enter)
            {
                if (soundEnabled) soundManager.playSoundEffect("select");
                return;
            }
        }
    }
}

void Menu::updateSelection()
{
    if (menuState == MAIN_MENU)
    {
        for (int i = 0; i < 5; ++i) // ahora son 5 botones
        {
            float baseScale = 0.8f;
            float scaleFactor = (i == selectedIndex) ? baseScale * 1.2f : baseScale;
            buttons[i].setScale(scaleFactor, scaleFactor);
        }
    }
    else if (menuState == OPTIONS_MENU)
    {
        for (int i = 0; i < 4; ++i)
        {
            float scaleFactor = (i == selectedIndex) ? 1.2f : 0.8f;
            optionButtons[i].setScale(scaleFactor, scaleFactor);
        }
    }
}

void Menu::loadCreditosMenu()
{
    menuState = CREDITOS_MENU;
    creditosIndex = 0;

    int creditosWidth = 905 / 3;
    int creditosHeight = 226;
    float spacing = creditosWidth * 1.05f;
    float escala = 0.8f;

    for (int i = 0; i < 3; ++i)
    {
        creditosButtons[i].setTexture(creditosTexture);
        creditosButtons[i].setOrigin(creditosWidth / 2.f, creditosHeight / 2.f);
        creditosButtons[i].setScale(escala, escala);
        creditosButtons[i].setColor(sf::Color::White);
        creditosButtons[i].setPosition(
            window.getSize().x / 2.f - spacing + i * spacing,
            window.getSize().y / 2.f
        );
    }

    creditosButtons[0].setTextureRect(sf::IntRect(0 * creditosWidth, 0, creditosWidth + 8, creditosHeight));
    creditosButtons[1].setTextureRect(sf::IntRect(1 * creditosWidth + 9, 0, creditosWidth - 15, creditosHeight));
    creditosButtons[2].setTextureRect(sf::IntRect(2 * creditosWidth - 7, 0, creditosWidth + 6, creditosHeight));

    updateSelection();
}

void Menu::render()
{
    window.clear(sf::Color::Black);
    window.draw(background);

    if (menuState == MAIN_MENU)
    {
        for (int i = 0; i < 5; ++i)
            window.draw(buttons[i]);
    }
    else if (menuState == OPTIONS_MENU)
    {
        for (int i = 0; i < 4; ++i)
            window.draw(optionButtons[i]);
    }
    else if (menuState == CREDITOS_MENU)
    {
        for (int i = 0; i < 3; ++i)
            window.draw(creditosButtons[i]);
    }

    window.display();
}

void Menu::pedirNombre()
{
    sf::Font fuente;
    if (!fuente.loadFromFile("Assets/Fonts/Retro.ttf")) {
        std::cout << "[ERROR] No se pudo cargar la fuente." << std::endl;
        return;
    }

    sf::Text texto("Ingrese su nombre:", fuente, 28);
    texto.setFillColor(sf::Color::White);
    texto.setOutlineColor(sf::Color::Black);
    texto.setOutlineThickness(2.f);
    texto.setOrigin(texto.getLocalBounds().width / 2.f, texto.getLocalBounds().height / 2.f);
    texto.setPosition(window.getSize().x / 2.f, window.getSize().y / 2.f - 50.f);

    sf::Text entradaTexto("_", fuente, 32);
    entradaTexto.setFillColor(sf::Color::Yellow);
    entradaTexto.setOutlineColor(sf::Color::Black);
    entradaTexto.setOutlineThickness(1.5f);
    entradaTexto.setPosition(window.getSize().x / 2.f, window.getSize().y / 2.f);
    entradaTexto.setOrigin(entradaTexto.getLocalBounds().width / 2.f, entradaTexto.getLocalBounds().height / 2.f);

    std::string entrada;

    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::TextEntered)
            {
                if (event.text.unicode == '\b' && !entrada.empty()) {
                    entrada.pop_back();
                }
                else if (event.text.unicode < 128 &&
                         entrada.size() < 12 &&
                         std::isalnum(static_cast<char>(event.text.unicode))) {
                    entrada += static_cast<char>(event.text.unicode);
                }
                entradaTexto.setString(entrada + "_");
                entradaTexto.setOrigin(entradaTexto.getLocalBounds().width / 2.f, entradaTexto.getLocalBounds().height / 2.f);
            }

            if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Enter && !entrada.empty()) {
                nombreJugador = entrada;
                return;
            }

            if (event.type == sf::Event::Closed) {
                window.close();
                return;
            }
        }

        window.clear(sf::Color::Black);
        window.draw(texto);
        window.draw(entradaTexto);
        window.display();
    }
}
