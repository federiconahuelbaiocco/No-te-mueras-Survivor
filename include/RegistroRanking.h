#pragma once
#include <string>
#include <cstring>
#include "Personaje.h"


class RegistroRanking {
private:
    char _nombre[9];
    int _score;
    int _nivel;
    float _duracion;

public:


    RegistroRanking();

    void setDatos(const std::string& nombreJugador, Personaje* personaje, float duracionPartida);

    void setNombre(const std::string& nombreJugador);
    void setScore(int score);
    void setNivel(int nivel);
    void setDuracion(float duracionPartida);


    const char* getNombre() const;
    int getScore() const;
    int getNivel() const;
    float getDuracion() const;
};
