// B.3: ¿qué tan importante es la función hash? Misma tabla y mismo rehash, distinta función.
#include <iostream>
#include "csvLoader.h"

int main() {
    Graph graph;
    Carga carga = loadGraph("data/EuropeCities2026.csv", graph);
    if (carga.rutas.empty()) { std::cerr << "No se pudo cargar el CSV\n"; return 1; }

    // Predicción escrita antes de correr: las letras minúsculas (97..122) caen en casillas
    // distintas con "primer carácter mod m", así que a lo sumo se usan 26 casillas y la lista
    // más larga será la letra inicial más común (~9). Con la polinomial espero ~3.
    std::cout << "Predicción -> lista más larga: polinomial ~3, primer carácter ~9\n\n";

    struct { const char* name; FuncionHash fn; } functions[] = {
        {"polinomial base 31", &HashTable::hash},
        {"primer caracter mod m", &HashTable::primerCaracter},
    };

    for (const auto& f : functions) {
        HashTable table;
        table.fn = f.fn;
        for (size_t i = 0; i < graph.nombres.size(); ++i) table.insert(normalizar(graph.nombres[i]), i);

        EstadisticasHash e = table.stats();
        std::cout << f.name << ":\n"
                  << "  m final = " << e.m << ", n = " << e.n << ", alpha = " << e.alpha << "\n"
                  << "  casillas vacias = " << e.vacias << ", lista mas larga = " << e.mayor
                  << ", rehashes = " << e.rehashes << "\n"
                  << "  comparaciones promedio (busqueda exitosa) = " << e.promedio << "\n\n";
    }
    return 0;
}
