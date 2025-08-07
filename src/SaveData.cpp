#include "SaveData.h"
#include <iostream>

void SaveData::imprimirResumen() const {
    std::cout
        << "=== SaveData Resumen ===\n"
        << "Jugador   : " << nombreJugador << "\n"
        << "Posición  : (" << posX << ", " << posY << ")\n"
        << "Vida      : " << vida << " / " << vidaMaxima << "\n"
        << "XP        : " << xp << " / " << xpParaSubir << "\n"
        << "Nivel     : " << nivel << "\n"
        << "Daño      : " << danio << "\n"
        << "Score     : " << score << "\n"
        << "========================\n";
}
