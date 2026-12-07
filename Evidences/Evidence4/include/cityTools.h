#pragma once
// Operaciones sobre las ciudades del grafo: orden alfabético, recorridos y rutas.
#include <iostream>
#include <string>
#include <vector>
#include "graph.h"
#include "sorting.h"
#include "ui.h"


// Todas las ciudades ordenadas con Heap Sort; `comparisons` recibe el costo.
inline std::vector<Ciudad> sortedCities(const Graph& graph, size_t& comparisons) {
    std::vector<Ciudad> cities;
    for (size_t i = 0; i < graph.nombres.size(); ++i)
        cities.push_back({normalizar(graph.nombres[i]), graph.nombres[i], (int)i});
    comparisons = ordenarCiudades(cities);
    return cities;
}

inline std::vector<int> toIndices(const std::vector<Ciudad>& cities) {
    std::vector<int> indices;
    for (const Ciudad& c : cities) indices.push_back(c.idx);
    return indices;
}

// Posición (desde 1) de `name` si se ordenara comparando los string tal cual (bytes UTF-8).
inline int rawPosition(const Graph& graph, const std::string& name) {
    int position = 1;
    for (const std::string& other : graph.nombres) if (other < name) position++;
    return position;
}

// Pide al usuario su predicción de una posición y la compara con la real.
inline void askPrediction(const Graph& graph, const std::vector<Ciudad>& sorted, const std::string& name) {
    int v = graph.getVertexIndex(name);
    if (v == -1) return;
    std::string answer;
    if (!readLine("Predice la posición de " + name + " (Enter para omitir): ", answer)) return;

    int real = 0;
    for (size_t i = 0; i < sorted.size(); ++i) if (sorted[i].idx == v) real = i + 1;
    std::cout << "  Tu predicción: " << (answer.empty() ? "-" : answer) << " | real: " << real
              << " | si compararas los string tal cual: " << rawPosition(graph, graph.nombres[v]) << "\n";
}


// Ciudades (en orden alfabético) que no están en `visited`, separadas por ", " (o "-").
inline std::string unreachable(const Graph& graph, const std::vector<Ciudad>& sorted, const std::vector<int>& visited) {
    std::vector<bool> seen(graph.nombres.size(), false);
    for (int v : visited) seen[v] = true;
    std::string list;
    for (const Ciudad& c : sorted)
        if (!seen[c.idx]) list += (list.empty() ? "" : ", ") + c.nombre;
    return "No alcanzables: " + (list.empty() ? "-" : list);
}

struct Totales { long long km = 0, minutes = 0; int legs = 0; };

inline Totales pathTotals(const Graph& graph, const std::vector<int>& path, Medio medium) {
    Totales t;
    for (size_t i = 0; i + 1 < path.size(); ++i) {
        const Arista* e = graph.findEdge(path[i], path[i + 1]);
        t.km += e->km[medium];
        t.minutes += e->minutos[medium];
        t.legs++;
    }
    return t;
}

// Resultado de un Dijkstra mostrado en pantalla.
struct Respuesta {
    std::vector<int> path;
    Totales totals;
};

inline Respuesta showRoute(const Graph& graph, int from, int to, Medio medium, Metrica metric) {
    ResultadoDijkstra r = graph.Dijkstra(from, medium, metric);
    Respuesta answer;
    answer.path = graph.ruta(r, to);
    if (answer.path.empty()) return answer;

    answer.totals = pathTotals(graph, answer.path, medium);
    std::cout << "  " << (metric == KM ? "Más corta (km)    " : "Más rápida (tiempo)") << ": " << graph.camino(r, to) << "\n"
              << "      Total: " << answer.totals.km << " km, " << formatTime(answer.totals.minutes) << " h, "
              << answer.totals.legs << (answer.totals.legs == 1 ? " tramo" : " tramos") << "\n"
              << "      Dijkstra: push=" << r.push << " pop=" << r.pop << " descartados=" << r.descartados
              << " relajaciones=" << r.relajaciones << "\n";
    return answer;
}

