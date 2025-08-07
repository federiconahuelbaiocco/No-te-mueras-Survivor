#pragma once
#include <string>
#include <vector>
#include <SFML/Graphics.hpp>

class RankingManager {
public:
    struct Entry {
        std::string name;
        int score;
        int nivel;
        float duracion;
    };

    explicit RankingManager(int topN = 10);

    // Cargar y guardar desde archivo
    bool load(const std::string& filename = "rankings.txt");
    bool save(const std::string& filename = "rankings.txt") const;

    // Agregar entrada al ranking
    void addEntry(const std::string& name, int score, int nivel, float duracion);

    // Obtener todas las entradas
    const std::vector<Entry>& getEntries() const;

    // Mostrar ranking visual con botones
    void mostrarRanking(sf::RenderWindow& window) const;

private:
    int maxEntries = 10;
    std::vector<Entry> entries;

    // sf::Texture botonesTexture;
    // sf::Sprite btnScore, btnNivel, btnDuracion;
};
