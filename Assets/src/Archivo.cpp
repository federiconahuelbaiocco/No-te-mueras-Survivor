#include "Archivo.h"
#include <iostream>
#include <cstring>


Archivo::Archivo(const char* n) {
    std::strcpy(_nombre, n);
    _tamanioRegistro = sizeof(RegistroRanking);
}


bool Archivo::agregarRegistro(const RegistroRanking& reg) {
    FILE* pFile = fopen(_nombre, "ab");
    if (pFile == nullptr) {
        std::cout << "[ERROR] No se pudo abrir el archivo para escritura: " << _nombre << std::endl;
        return false;
    }

    bool escribio = fwrite(&reg, _tamanioRegistro, 1, pFile);
    fclose(pFile);
    return escribio;
}


int Archivo::getCantidadRegistros() {
    FILE* pArchivo = fopen(_nombre, "rb");
    if (pArchivo == nullptr) {
        std::cout << "[ERROR] No se pudo abrir el archivo para lectura: " << _nombre << std::endl;
        return 0;
    }

    fseek(pArchivo, 0, SEEK_END);
    int total = ftell(pArchivo);
    fclose(pArchivo);

    return total / _tamanioRegistro;
}

RegistroRanking Archivo::Leer(int posicion) {
    FILE* pArchivo = fopen(_nombre, "rb");
    if (pArchivo == nullptr) {
        std::cout << "No se pudo abrir el archivo para lectura: " << _nombre << std::endl;
        return RegistroRanking();
    }

    int totalRegistros = getCantidadRegistros();

    if (posicion < 0 || posicion >= totalRegistros) {
        std::cout << "Posición fuera de rango en Leer(). Pos: " << posicion << std::endl;
        fclose(pArchivo);
        return RegistroRanking();
    }

    RegistroRanking reg;
    fseek(pArchivo, _tamanioRegistro * posicion, SEEK_SET);
    int leyo = fread(&reg, _tamanioRegistro, 1, pArchivo);
    fclose(pArchivo);

    if (leyo != 1) {
        std::cout << "Fallo en lectura de registro en posición " << posicion << std::endl;
        return RegistroRanking();
    }

    return reg;
}
