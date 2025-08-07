#include "SaveSystem.h"
#include <fstream>

std::string SaveSystem::getFilename(int slot) {
    return "save" + std::to_string(slot) + ".dat";
}

bool SaveSystem::guardarPartida(const SaveData& data, int slot) {
    const std::string file = getFilename(slot);
    std::ofstream out(file, std::ios::binary | std::ios::trunc);
    if (!out.is_open()) return false;
    out.write(reinterpret_cast<const char*>(&data), sizeof(SaveData));
    return out.good();
}

bool SaveSystem::cargarPartida(SaveData& data, int slot) {
    const std::string file = getFilename(slot);
    std::ifstream in(file, std::ios::binary);
    if (!in.is_open()) return false;
    in.read(reinterpret_cast<char*>(&data), sizeof(SaveData));
    return in.gcount() == sizeof(SaveData);
}

bool SaveSystem::existePartida(int slot) {
    const std::string file = getFilename(slot);
    std::ifstream in(file, std::ios::binary);
    return in.is_open();
}
std::string SaveSystem::obtenerNombreJugador(int slot) {
    std::string file = getFilename(slot);
    std::ifstream in(file, std::ios::binary);
    if (!in) return "";                     // no existe o no se abre

    SaveData sd;
    in.read(reinterpret_cast<char*>(&sd), sizeof(sd));
    if (!in) return "";                     // lectura incompleta

    return std::string(sd.getNombre());     // convierte el char[30]
}

