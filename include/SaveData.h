#pragma once
#include <string>
#include <cstring>

class SaveData {
private:
    char nombreJugador[30];
    float posX, posY;
    int vida, vidaMaxima;
    int xp, xpParaSubir;
    int nivel, danio, score;

public:
    SaveData() = default;

    SaveData(const std::string& nombre, float x, float y, int v, int vMax, int xp,
             int xpSubir, int nivel, int danio, int score)
        : posX(x), posY(y), vida(v), vidaMaxima(vMax), xp(xp), xpParaSubir(xpSubir),
          nivel(nivel), danio(danio), score(score)
    {
        std::strncpy(nombreJugador, nombre.c_str(), sizeof(nombreJugador));
        nombreJugador[sizeof(nombreJugador) - 1] = '\0';
    }

    const char* getNombre() const { return nombreJugador; }
    float getX() const { return posX; }
    float getY() const { return posY; }
    int getVida() const { return vida; }
    int getVidaMaxima() const { return vidaMaxima; }
    int getXP() const { return xp; }
    int getXPParaSubir() const { return xpParaSubir; }
    int getNivel() const { return nivel; }
    int getDanio() const { return danio; }
    int getScore() const { return score; }

    // Métodos de utilidad (si querés extenderlos más adelante)
    void imprimirResumen() const;
};
