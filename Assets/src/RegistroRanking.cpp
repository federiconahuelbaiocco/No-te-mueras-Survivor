#include "RegistroRanking.h"
#include "Personaje.h"
#include <cstring>
#include <iostream>
#include <string>

RegistroRanking::RegistroRanking() {
    std::memset(_nombre, 0, sizeof(_nombre));;
    _score = 0;
    _nivel = 0;
    _duracion = 0.0f;
}

void RegistroRanking::setDatos(const std::string& nombreJugador, Personaje* personaje, float duracionPartida) {
    if (!personaje) {
        std::cout << "ERROR Personaje es nullptr ";
        return;
    }
    std::string nombreFinal;
    std::memset(_nombre, 0, sizeof(_nombre));
    if(nombreFinal == ""){
    std::string nombreJugador = "SinNombre";
    }
    nombreFinal = nombreJugador;
    std::strcpy(_nombre, nombreFinal.c_str());

    _score = personaje->getScore();
    _nivel = personaje->getNivel();
    _duracion = duracionPartida;
}

    void RegistroRanking::setNombre(const std::string& nombreJugador){
        std::strcpy(_nombre, nombreJugador.c_str());
    }

    void RegistroRanking::setScore(int score){
        _score = score;
    }
    void RegistroRanking::setNivel(int nivel){
        _nivel = nivel;
    }
    void RegistroRanking::setDuracion(float duracionPartida){
            _duracion = duracionPartida;
    }


    const char* RegistroRanking::getNombre() const{
            return _nombre;
    }
    int RegistroRanking::getScore() const{
            return _score;
    }
    int RegistroRanking::getNivel() const{
            return _nivel;
    }
    float RegistroRanking::getDuracion() const{
            return _duracion;
    }
