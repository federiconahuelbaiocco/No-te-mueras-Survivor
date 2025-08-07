#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>
#include <cstring>
#include "Menu.h"
#include "Gameplay.h"
#include "SoundManager.h"
#include "RegistroRanking.h"
#include "Archivo.h"
#include "rankingManager.h"

int main() {
    sf::RenderWindow window({1000, 650}, "Survivor - Menú");
    SoundManager soundManager;
    RankingManager rm;

    int estado = 0;
    bool partidaPausada = false;
    Gameplay* partida = nullptr;
    std::string nombreJugador;

    while (window.isOpen() && estado != -1) {
        if (estado == 0) {
            Menu menu(window, soundManager, partidaPausada);
            estado = menu.run();
            nombreJugador = menu.getNombreJugador();
        }

        else if (estado == 1) {
            partida = new Gameplay(window, soundManager, nombreJugador);
            int resultado = partida->run();

            if (resultado == 2)
                partidaPausada = true;
            else
                partidaPausada = false;

            if (resultado != 2) {
                delete partida;
                partida = nullptr;
            }

            estado = 0;
        }

        else if (estado == 2) {
            if (partida) {
                int resultado = partida->run();

                if (resultado == 2)
                    partidaPausada = true;
                else
                    partidaPausada = false;

                if (resultado != 2) {
                    delete partida;
                    partida = nullptr;
                }
            }

            estado = 0;
        }

        else if (estado == 3) {
            rm.mostrarRankingInteractivo(window);
            estado = 0;
        }

        else if (estado == -1) {
            window.close();
        }

        else {
            estado = 0;
        }
    }

    if (partida) {
        delete partida;
        partida = nullptr;
    }

    return 0;
}
