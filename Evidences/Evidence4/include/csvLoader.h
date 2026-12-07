#pragma once
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include "graph.h"

// Separa una línea por comas (los nombres del archivo no traen comas).
inline std::vector<std::string> splitCsv(const std::string& line) {
    std::vector<std::string> fields;
    std::stringstream ss(line);
    std::string field;
    while (std::getline(ss, field, ',')) fields.push_back(field);
    if (!line.empty() && line.back() == ',') fields.push_back("");
    return fields;
}

// Convierte "h:mm" a minutos. Regresa false si el formato o los minutos son inválidos.
inline bool parseDuration(const std::string& text, int& minutes) {
    size_t colon = text.find(':');
    if (colon == std::string::npos || colon == 0 || colon + 3 != text.size()) return false;
    for (size_t i = 0; i < text.size(); ++i)
        if (i != colon && !isdigit((unsigned char)text[i])) return false;
    int mm = std::stoi(text.substr(colon + 1));
    if (mm > 59) return false;
    minutes = std::stoi(text.substr(0, colon)) * 60 + mm;
    return true;
}

// Convierte un entero positivo (km).
inline bool parseKm(const std::string& text, int& km) {
    if (text.empty() || text.size() > 6) return false;
    for (char c : text) if (!isdigit((unsigned char)c)) return false;
    km = std::stoi(text);
    return km > 0;
}

// Lee el par (tiempo, distancia) de un medio. Ambos vacíos = el medio no existe.
inline bool parseMode(const std::string& time, const std::string& km, Arista& edge, Medio mode) {
    if (time.empty() && km.empty()) return true;
    return parseDuration(time, edge.minutos[mode]) && parseKm(km, edge.km[mode]);
}

// Un renglón válido del archivo.
struct Ruta {
    std::string origen, destino;
    Arista datos;
};

struct Carga {
    std::vector<Ruta> rutas;           // renglones válidos, en orden del archivo
    std::vector<std::string> errores;  // un mensaje por renglón descartado
    int leidos = 0;                    // renglones de datos (sin encabezado)
};

// Regresa el motivo por el que el renglón se descarta, o "" si es válido.
inline std::string validateRow(const std::vector<std::string>& f, Arista& edge) {
    if (f.size() != 6) return "no tiene exactamente 6 campos";
    if (f[0].empty() || f[1].empty()) return "ciudad de origen o destino vacía";
    if (normalizar(f[0]) == normalizar(f[1])) return "origen y destino son la misma ciudad";
    if (!parseMode(f[2], f[3], edge, TREN)) return "tiempo o distancia de tren inválidos";
    if (!parseMode(f[4], f[5], edge, CARRO)) return "tiempo o distancia de carro inválidos";
    if (!edge.existe(TREN) && !edge.existe(CARRO)) return "sin datos de tren ni de carro";
    return "";
}

// True si el grafo ya tiene la conexión origen -> destino.
inline bool hasEdge(const Graph& g, const std::string& from, const std::string& to) {
    int u = g.getVertexIndex(from), v = g.getVertexIndex(to);
    if (u == -1 || v == -1) return false;
    for (const Arista& e : g.adj[u]) if (e.destino == v) return true;
    return false;
}

// Lee el CSV y construye el grafo. Las ciudades se agregan solo desde renglones válidos;
// los inválidos o repetidos (se conserva el primero) se omiten y quedan en `carga.errores`.
inline Carga loadGraph(const std::string& path, Graph& graph) {
    Carga carga;
    std::ifstream file(path);
    if (!file) file.open("../" + path);  // ejecutado desde __release__/
    std::string line;
    int lineNumber = 0;

    while (std::getline(file, line)) {
        lineNumber++;
        if (lineNumber == 1) continue;  // encabezado
        if (!line.empty() && line.back() == '\r') line.pop_back();
        carga.leidos++;

        std::vector<std::string> f = splitCsv(line);
        Arista edge;
        std::string reason = validateRow(f, edge);
        if (reason.empty() && hasEdge(graph, f[0], f[1])) reason = "conexión repetida (se conserva la primera)";

        if (!reason.empty()) {
            carga.errores.push_back("Línea " + std::to_string(lineNumber) + ": " + reason + "  [" + line + "]");
            continue;
        }

        graph.addEdge(graph.addVertex(f[0]), graph.addVertex(f[1]), edge);
        carga.rutas.push_back({f[0], f[1], edge});
    }
    return carga;
}

// Muestra los renglones descartados y el resumen de la carga.
inline void printLoadSummary(const Carga& carga, const Graph& graph) {
    for (const std::string& e : carga.errores) std::cout << "  " << e << "\n";
    std::cout << "Renglones leidos: " << carga.leidos
              << ", validos: " << carga.rutas.size()
              << ", descartados: " << carga.errores.size() << "\n"
              << "Ciudades en el grafo: " << graph.nombres.size() << "\n";
    graph.indice.printStats();
}
