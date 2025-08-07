#include <SFML/Graphics.hpp>
#include <memory>
#include "Menu.h"
#include "Gameplay.h"
#include "SoundManager.h"
#include "SaveSystem.h"
#include "SaveData.h"
#include "RankingManager.h"
#include <iostream>

int main()
{
    sf::RenderWindow window({1000, 650}, "Survivor - Menú");
    SoundManager soundManager;

    int estado = 0;
    bool partidaPausada = false;
    std::unique_ptr<Gameplay> partida;
    std::string nombreJugador;

    while (window.isOpen() && estado != -1)
    {
        if (estado == 0)
        {
            Menu menu(window, soundManager, partidaPausada);
            estado = menu.run();
            nombreJugador = menu.getNombreJugador();
            partidaPausada = false;
        }

        else if (estado == 1)
        {
            partida = std::make_unique<Gameplay>(window, soundManager, nombreJugador);
            int resultado = partida->run();
            partidaPausada = (resultado == 2);

            if (partida)
            {
                RankingManager rm(10);
                rm.load("rankings.txt");
                int score = partida->getPersonaje()->getScore();
                int nivel = partida->getPersonaje()->getNivel();
                float duracion = partida->getDuracionPartida();
                rm.addEntry(nombreJugador, score, nivel, duracion);
                rm.save("rankings.txt");
            }

            estado = 0;
        }

        else if (estado == 2)
        {
            if (partida)
            {
                int resultado = partida->run();
                partidaPausada = (resultado == 2);

                RankingManager rm(10);
                rm.load("rankings.txt");
                int score = partida->getPersonaje()->getScore();
                int nivel = partida->getPersonaje()->getNivel();
                float duracion = partida->getDuracionPartida();
                rm.addEntry(nombreJugador, score, nivel, duracion);
                rm.save("rankings.txt");
            }

            estado = 0;
        }

        else if (estado >= 11 && estado <= 13)
        {
            int slot = estado - 10;
            if (!SaveSystem::existePartida(slot))
            {
                estado = 0;
                continue;
            }

            partida = std::make_unique<Gameplay>(window, soundManager, nombreJugador);
            if (partida->cargarPartida(slot))
            {
                int resultado = partida->run();
                partidaPausada = (resultado == 2);

                if (partida)
                {
                    RankingManager rm(10);
                    rm.load("rankings.txt");
                    int score = partida->getPersonaje()->getScore();
                    int nivel = partida->getPersonaje()->getNivel();
                    float duracion = partida->getDuracionPartida();
                    rm.addEntry(nombreJugador, score, nivel, duracion);
                    rm.save("rankings.txt");
                }
            }

            estado = 0;
        }

        else if (estado == 3)
        {
            RankingManager rm(10);
            rm.load("rankings.txt");
            rm.mostrarRanking(window);
            estado = 0;
        }

        else if (estado == -1)
        {
            window.close();
        }

        else
        {
            estado = 0;
        }
    }

    return 0;
}
