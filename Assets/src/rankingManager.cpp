#include "rankingManager.h"
#include <iostream>
#include <algorithm>
#include <vector>
#include <cstring>
#include <cctype>

RankingManager::RankingManager() : _vecReg(nullptr), _cantidadRegistros(0) {}

RankingManager::~RankingManager() {
    delete[] _vecReg;
    _vecReg = nullptr;
    _cantidadRegistros = 0;
}

bool RankingManager::cargarRegistrosVector(Archivo& gestorArchivo) {
    int cantReg = gestorArchivo.getCantidadRegistros();
    if (cantReg == 0) {
        std::cout << "[ERROR] No se pudieron leer registros del Ranking." << std::endl;
        return false;
    }

    std::vector<RegistroRanking> registrosValidos;

    for (int i = 0; i < cantReg; ++i) {
        RegistroRanking reg = gestorArchivo.Leer(i);

        // Validación: al menos un carácter imprimible en nombre[]
        bool nombreValido = false;
        for (int j = 0; j < sizeof(reg.getNombre()); ++j) {
            if (std::isprint(reg.getNombre()[j]) && reg.getNombre()[j] != '\0') {
                nombreValido = true;
                break;
            }
        }

        if (!nombreValido) {
            std::cout << "[WARN] Registro #" << i << " tiene nombre inválido. Ignorado.\n";
            continue;
        }

        registrosValidos.push_back(reg);
    }

    _cantidadRegistros = registrosValidos.size();
    if (_cantidadRegistros == 0) {
        std::cout << "[ERROR] No hay registros válidos para mostrar.\n";
        return false;
    }

    _vecReg = new RegistroRanking[_cantidadRegistros];
    if (!_vecReg) {
        std::cout << "[ERROR] Fallo al reservar memoria para registros válidos.\n";
        return false;
    }

    std::copy(registrosValidos.begin(), registrosValidos.end(), _vecReg);
    return true;
}

void RankingManager::ordenarPorScoreDescendente() {
    for (int i = 0; i < _cantidadRegistros - 1; ++i) {
        for (int j = 0; j < _cantidadRegistros - i - 1; ++j) {
            if (_vecReg[j].getScore() < _vecReg[j + 1].getScore()) {
                std::swap(_vecReg[j], _vecReg[j + 1]);
            }
        }
    }
}

void RankingManager::ordenarPorNivelDescendente() {
    for (int i = 0; i < _cantidadRegistros - 1; ++i) {
        for (int j = 0; j < _cantidadRegistros - i - 1; ++j) {
            if (_vecReg[j].getNivel() < _vecReg[j + 1].getNivel()) {
                std::swap(_vecReg[j], _vecReg[j + 1]);
            }
        }
    }
}

void RankingManager::ordenarPorDuracionDescendente() {
    for (int i = 0; i < _cantidadRegistros - 1; ++i) {
        for (int j = 0; j < _cantidadRegistros - i - 1; ++j) {
            if (_vecReg[j].getDuracion() < _vecReg[j + 1].getDuracion()) {
                std::swap(_vecReg[j], _vecReg[j + 1]);
            }
        }
    }
}

RegistroRanking RankingManager::getRegistro(int index) const {
    if (index < 0 || index >= _cantidadRegistros) {
        return RegistroRanking();
    }
    return _vecReg[index];
}

int RankingManager::getCantidadRegistros() const {
    return _cantidadRegistros;
}


void RankingManager::mostrarRankingInteractivo(sf::RenderWindow& window) {
    Archivo archivo;
    RankingManager rm;

    if (!rm.cargarRegistrosVector(archivo)) return;

    ModoOrdenamiento ordenActual = POR_SCORE;
    rm.ordenarPorScoreDescendente();

    sf::Font fuente;
    if (!fuente.loadFromFile("Assets/Fonts/Retro.ttf")) return;

    sf::Text titulo("RANKING DE JUGADORES", fuente, 36);
    titulo.setFillColor(sf::Color::Yellow);
    titulo.setOutlineColor(sf::Color::Black);
    titulo.setOutlineThickness(2.f);
    titulo.setOrigin(titulo.getLocalBounds().width / 2.f, titulo.getLocalBounds().height / 2.f);
    titulo.setPosition(window.getSize().x / 2.f, 80.f);

    sf::Text salir("Presioná ESC para volver", fuente, 20);
    salir.setFillColor(sf::Color::White);
    salir.setPosition(20.f, window.getSize().y - 40.f);

    sf::RectangleShape botonScore({140, 40});
    sf::RectangleShape botonNivel({140, 40});
    sf::RectangleShape botonTiempo({140, 40});

    botonScore.setPosition(100.f, 20.f);
    botonNivel.setPosition(260.f, 20.f);
    botonTiempo.setPosition(420.f, 20.f);

    sf::Text textoScore("Score", fuente, 20);
    sf::Text textoNivel("Nivel", fuente, 20);
    sf::Text textoTiempo("Duracion", fuente, 14);

    textoScore.setPosition(botonScore.getPosition().x + 30.f, botonScore.getPosition().y + 8.f);
    textoNivel.setPosition(botonNivel.getPosition().x + 30.f, botonNivel.getPosition().y + 8.f);
    textoTiempo.setPosition(botonTiempo.getPosition().x + 20.f, botonTiempo.getPosition().y + 8.f);

    auto generarFilas = [&](std::vector<sf::Text>& filas) {
        filas.clear();
        const int maxMostrar = std::min(10, rm.getCantidadRegistros());
        float inicioY = window.getSize().y / 2.f - (maxMostrar * 16.f);

        for (int i = 0; i < maxMostrar; ++i) {
            RegistroRanking reg = rm.getRegistro(i);

            char nombreSeguro[9];
            std::memcpy(nombreSeguro, reg.getNombre(), 8);
            nombreSeguro[8] = '\0';

            std::string nombre = (nombreSeguro[0] != '\0') ? std::string(nombreSeguro) : "SinNombre";
            if (nombre.length() > 12)
                nombre = nombre.substr(0, 12) + "...";

            std::string texto = std::to_string(i + 1) + ". " + nombre +
                "  | Score: " + std::to_string(reg.getScore()) +
                "  | Nivel: " + std::to_string(reg.getNivel()) +
                "  | Tiempo: " + std::to_string(static_cast<int>(reg.getDuracion())) + "s";

            sf::Text fila(texto, fuente, 18);
            fila.setFillColor(sf::Color::White);
            fila.setOutlineColor(sf::Color::Black);
            fila.setOutlineThickness(1.5f);
            fila.setOrigin(fila.getLocalBounds().width / 2.f, fila.getLocalBounds().height / 2.f);
            fila.setPosition(window.getSize().x / 2.f, inicioY + i * 32.f);
            filas.push_back(fila);
        }
    };

    std::vector<sf::Text> filas;
    generarFilas(filas);

    bool mostrando = true;
    while (mostrando && window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();

            if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)
                mostrando = false;

            if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));

                if (botonScore.getGlobalBounds().contains(mouse)) {
                    ordenActual = POR_SCORE;
                    rm.ordenarPorScoreDescendente();
                    generarFilas(filas);
                } else if (botonNivel.getGlobalBounds().contains(mouse)) {
                    ordenActual = POR_NIVEL;
                    rm.ordenarPorNivelDescendente();
                    generarFilas(filas);
                } else if (botonTiempo.getGlobalBounds().contains(mouse)) {
                    ordenActual = POR_DURACION;
                    rm.ordenarPorDuracionDescendente();
                    generarFilas(filas);
                }
            }
        }

        botonScore.setFillColor(ordenActual == POR_SCORE ? sf::Color::Green : sf::Color(150, 150, 250));
        botonNivel.setFillColor(ordenActual == POR_NIVEL ? sf::Color::Green : sf::Color(150, 150, 250));
        botonTiempo.setFillColor(ordenActual == POR_DURACION ? sf::Color::Green : sf::Color(150, 150, 250));

        window.clear(sf::Color::Black);
        window.draw(titulo);
        window.draw(botonScore); window.draw(textoScore);
        window.draw(botonNivel); window.draw(textoNivel);
        window.draw(botonTiempo); window.draw(textoTiempo);
        for (auto& fila : filas)
            window.draw(fila);
        window.draw(salir);
        window.display();
    }
}
