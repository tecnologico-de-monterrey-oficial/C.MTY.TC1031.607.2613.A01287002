// Parte B: lectura del CSV, menú y experimentos. (B.1: carga y validación)
#include <iostream>
#include "csvLoader.h"

int main() {
    Graph graph;
    Carga carga = loadGraph("data/EuropeCities2026.csv", graph);

    std::cout << "== Carga de data/EuropeCities2026.csv ==\n";
    printLoadSummary(carga, graph);
    return 0;
}
