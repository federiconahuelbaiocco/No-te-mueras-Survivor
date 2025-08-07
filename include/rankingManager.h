#pragma once
#include "RegistroRanking.h"
#include "Archivo.h"
#include <SFML/Graphics.hpp>
class Archivo;

class RankingManager {
private:
    RegistroRanking* _vecReg;
    int _cantidadRegistros;

public:
    RankingManager();
    ~RankingManager();

    bool cargarRegistrosVector(Archivo& gestorArchivo);

    void ordenarPorScoreDescendente();
    void ordenarPorNivelDescendente();
    void ordenarPorDuracionDescendente();

    RegistroRanking getRegistro(int index) const;
    int getCantidadRegistros() const;

    enum ModoOrdenamiento {
    POR_SCORE,
    POR_NIVEL,
    POR_DURACION
    };

    void mostrarRankingInteractivo(sf::RenderWindow& window);
};


