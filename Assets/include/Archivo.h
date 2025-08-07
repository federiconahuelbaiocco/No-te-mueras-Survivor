#pragma once
#include "RegistroRanking.h"
#include <string>
#include <cstdio>

class Archivo {
private:
    char _nombre[30];
    int _tamanioRegistro;


public:
    Archivo(const char* n = "ArchivoRegistrosRanking.dat");
    bool agregarRegistro(const RegistroRanking& reg);
    RegistroRanking Leer(int posicion);
    int getCantidadRegistros();
};
