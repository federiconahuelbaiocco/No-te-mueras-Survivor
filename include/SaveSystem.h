#pragma once
#include <string>
#include "SaveData.h"

class SaveSystem {
public:

    static bool guardarPartida(const SaveData& data, int slot);
    static bool cargarPartida(SaveData& data, int slot);
    static bool existePartida(int slot);
    static std::string obtenerNombreJugador(int slot);

private:

    static std::string getFilename(int slot);
};
