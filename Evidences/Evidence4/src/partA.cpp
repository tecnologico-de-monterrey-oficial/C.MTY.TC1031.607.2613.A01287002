// Parte A: cada estructura probada con los datos reales de EuropeCities2026.csv.
#include <iostream>
#include "csvLoader.h"

const char* mediumName(Medio m) { return m == TREN ? "tren" : "carro"; }
const char* metricName(Metrica t) { return t == KM ? "km" : "min"; }

void printTraversal(const Graph& g, const char* name, const std::vector<int>& order) {
    std::cout << "  " << name << ": " << order.size() << " ciudades, primeras: ";
    for (size_t i = 0; i < order.size() && i < 8; ++i) std::cout << g.nombres[order[i]] << "; ";
    std::cout << "\n";
}

void printRoute(const Graph& g, int from, int to, Medio medium, Metrica metric) {
    ResultadoDijkstra r = g.Dijkstra(from, medium, metric);
    std::cout << "  " << mediumName(medium) << " por " << metricName(metric) << ": ";
    if (r.dist[to] == INF) std::cout << "sin ruta";
    else std::cout << r.dist[to] << " " << metricName(metric) << "  (" << g.camino(r, to) << ")";
    std::cout << "\n    push=" << r.push << " pop=" << r.pop << " descartados=" << r.descartados
              << " relajaciones=" << r.relajaciones << "\n";
}

int main() {
    Graph graph;
    std::vector<std::string> errors;
    int loaded = loadGraph("data/EuropeCities2026.csv", graph, errors);

    std::cout << "== Carga ==\n"
              << "Renglones válidos: " << loaded << ", ciudades: " << graph.nombres.size() << "\n"
              << "Renglones omitidos: " << errors.size() << "\n";
    for (const std::string& e : errors) std::cout << "  " << e << "\n";

    std::cout << "\n== Tabla hash ==\n";
    graph.indice.printStats();
    ResultadoBusqueda found = graph.indice.search(normalizar("MÁLAGA"));
    std::cout << "Búsqueda 'MÁLAGA' -> vértice " << found.valor << " (" << found.comparaciones << " comparaciones)\n";
    ResultadoBusqueda missing = graph.indice.search(normalizar("Atlantis"));
    std::cout << "Búsqueda 'Atlantis' -> " << (missing.encontrada ? "encontrada" : "no existe")
              << " (" << missing.comparaciones << " comparaciones)\n";

    int madrid = graph.getVertexIndex("Madrid");
    int berlin = graph.getVertexIndex("Berlin");

    std::cout << "\n== BFS / DFS desde Madrid ==\n";
    for (Medio m : {TREN, CARRO}) {
        std::cout << mediumName(m) << ":\n";
        printTraversal(graph, "BFS", graph.BFS(madrid, m));
        printTraversal(graph, "DFS", graph.DFS(madrid, m));
    }

    std::cout << "\n== Dijkstra: Madrid -> Berlin ==\n";
    for (Medio m : {TREN, CARRO})
        for (Metrica t : {KM, MIN}) printRoute(graph, madrid, berlin, m, t);

    return 0;
}
