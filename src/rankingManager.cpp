#include "RankingManager.h"
#include <fstream>
#include <algorithm>
#include <sstream>
#include <iomanip>

RankingManager::RankingManager(int topN)
    : maxEntries(topN)
{}

bool RankingManager::load(const std::string& filename) {
    entries.clear();
    std::ifstream in(filename);
    if (!in.is_open()) return false;

    std::string line;
    while (std::getline(in, line)) {
        if (line.empty()) continue;

        std::istringstream ss(line);
        std::string name;
        int score, nivel;
        float duracion;

        ss >> name >> score >> nivel >> duracion;
        if (ss.fail() || score < 0 || nivel < 0 || duracion < 0.f) continue;

        entries.push_back({name, score, nivel, duracion});
    }

    std::sort(entries.begin(), entries.end(),
              [](const Entry& a, const Entry& b){ return a.score > b.score; });

    if ((int)entries.size() > maxEntries)
        entries.resize(maxEntries);

    return true;
}

bool RankingManager::save(const std::string& filename) const {
    std::ofstream out(filename, std::ios::trunc);
    if (!out.is_open()) return false;

    for (const auto& e : entries) {
        out << e.name << " " << e.score << " " << e.nivel << " " << e.duracion << "\n";
    }

    return true;
}

void RankingManager::addEntry(const std::string& name, int score, int nivel, float duracion) {
    entries.push_back({name, score, nivel, duracion});

    std::sort(entries.begin(), entries.end(),
              [](const Entry& a, const Entry& b){ return a.score > b.score; });

    if ((int)entries.size() > maxEntries)
        entries.resize(maxEntries);
}

const std::vector<RankingManager::Entry>& RankingManager::getEntries() const {
    return entries;
}

void RankingManager::mostrarRanking(sf::RenderWindow& window) const {
    sf::Font font;
    font.loadFromFile("Assets/Fonts/Retro.ttf");

    // Cargar textura de botones personalizados
    sf::Texture botonTexture;
    botonTexture.loadFromFile("Assets/Menus/MenuIcons/iconsRamking.png");

    const int ancho = 249;
    const int alto = 99;

    // Etiqueta "Ordenar por:"
    sf::Text ordenLabel("Ordenar por:", font, 20);
    ordenLabel.setFillColor(sf::Color::White);
    ordenLabel.setPosition(50.f, 30.f);

    // Sprites de botones con recortes desde la textura
    sf::Sprite btnScore(botonTexture);
    btnScore.setTextureRect(sf::IntRect(ancho,  alto * 3, ancho, alto-15));
    btnScore.setPosition(200.f, 70.f);

    sf::Sprite btnNivel(botonTexture);
    btnNivel.setTextureRect(sf::IntRect(ancho, (alto+34) * 1, ancho, alto-23));
    btnNivel.setPosition(420.f, 70.f);

    sf::Sprite btnDuracion(botonTexture);
    btnDuracion.setTextureRect(sf::IntRect(0, alto * 3, ancho, alto-15));
    btnDuracion.setPosition(640.f, 70.f);

    // Textos sobre cada botón
    sf::Text textScore("Score", font, 16);
    textScore.setFillColor(sf::Color::White);
    textScore.setPosition(btnScore.getPosition().x + 75.f, btnScore.getPosition().y + 35.f);

    sf::Text textNivel("Nivel", font, 16);
    textNivel.setFillColor(sf::Color::White);
    textNivel.setPosition(btnNivel.getPosition().x + 75.f, btnNivel.getPosition().y + 35.f);

    sf::Text textDuracion("Duración", font, 16);
    textDuracion.setFillColor(sf::Color::White);
    textDuracion.setPosition(btnDuracion.getPosition().x + 65.f, btnDuracion.getPosition().y + 35.f);

    // Instrucción abajo
    sf::Text info("Presione ESC para volver", font, 18);
    info.setFillColor(sf::Color::White);
    info.setPosition((window.getSize().x - info.getLocalBounds().width) / 2.f,
                     window.getSize().y - 35.f);

    // Lista ordenable
    std::vector<Entry> copia = entries;
    enum Orden { POR_SCORE, POR_NIVEL, POR_DURACION };
    Orden ordenActual = POR_SCORE;

    auto aplicarOrden = [&](Orden criterio) {
        ordenActual = criterio;
        switch (criterio) {
            case POR_SCORE:
                std::sort(copia.begin(), copia.end(),
                          [](const Entry& a, const Entry& b) { return a.score > b.score; });
                break;
            case POR_NIVEL:
                std::sort(copia.begin(), copia.end(),
                          [](const Entry& a, const Entry& b) { return a.nivel > b.nivel; });
                break;
            case POR_DURACION:
                std::sort(copia.begin(), copia.end(),
                          [](const Entry& a, const Entry& b) { return a.duracion < b.duracion; });
                break;
        }
    };

    aplicarOrden(POR_SCORE);

    while (window.isOpen()) {
        sf::Event ev;
        while (window.pollEvent(ev)) {
            if (ev.type == sf::Event::Closed)
                window.close();
            else if (ev.type == sf::Event::KeyPressed && ev.key.code == sf::Keyboard::Escape)
                return;
            else if (ev.type == sf::Event::MouseButtonPressed && ev.mouseButton.button == sf::Mouse::Left) {
                sf::Vector2f mouse(ev.mouseButton.x, ev.mouseButton.y);
                if (btnScore.getGlobalBounds().contains(mouse)) aplicarOrden(POR_SCORE);
                if (btnNivel.getGlobalBounds().contains(mouse)) aplicarOrden(POR_NIVEL);
                if (btnDuracion.getGlobalBounds().contains(mouse)) aplicarOrden(POR_DURACION);
            }
        }

        window.clear(sf::Color::Black);
        window.draw(ordenLabel);
        window.draw(btnScore);
        window.draw(btnNivel);
        window.draw(btnDuracion);
        window.draw(textScore);
        window.draw(textNivel);
        window.draw(textDuracion);

        // Ranking visual
        for (size_t i = 0; i < copia.size(); ++i) {
            const auto& e = copia[i];
            int minutos = static_cast<int>(e.duracion) / 60;
            int segundos = static_cast<int>(e.duracion) % 60;

            std::ostringstream ss;
            ss << std::setw(2) << std::setfill('0') << minutos
               << "m " << std::setw(2) << std::setfill('0') << segundos << "s";

            sf::Text texto;
            texto.setFont(font);
            texto.setCharacterSize(22);
            texto.setFillColor(sf::Color::Yellow);
            texto.setString(std::to_string(i + 1) + ". " + e.name +
                            " | Nivel " + std::to_string(e.nivel) +
                            " | " + std::to_string(e.score) + " pts" +
                            " | " + ss.str());
            texto.setPosition(50.f, 190.f + i * 32.f); // espaciado bajado aún más
            window.draw(texto);
        }

        window.draw(info);
        window.display();
    }
}
