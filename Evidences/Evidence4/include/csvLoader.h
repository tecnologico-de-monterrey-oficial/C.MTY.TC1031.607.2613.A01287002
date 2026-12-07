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

// Carga el CSV en el grafo. Los renglones inválidos se omiten y se guarda el motivo en `errors`.
inline int loadGraph(const std::string& path, Graph& graph, std::vector<std::string>& errors) {
    std::ifstream file(path);
    std::string line;
    int lineNumber = 0, loaded = 0;

    while (std::getline(file, line)) {
        lineNumber++;
        if (lineNumber == 1) continue;  // encabezado
        if (!line.empty() && line.back() == '\r') line.pop_back();

        std::vector<std::string> f = splitCsv(line);
        Arista edge;
        std::string reason;

        if (f.size() != 6) reason = "no tiene 6 campos";
        else if (f[0].empty() || f[1].empty()) reason = "falta una ciudad";
        else if (!parseMode(f[2], f[3], edge, TREN)) reason = "tren inválido";
        else if (!parseMode(f[4], f[5], edge, CARRO)) reason = "carro inválido";

        if (!reason.empty()) {
            errors.push_back("Línea " + std::to_string(lineNumber) + ": " + reason + " -> " + line);
            continue;
        }

        int from = graph.addVertex(f[0]);
        int to = graph.addVertex(f[1]);
        if (edge.existe(TREN) || edge.existe(CARRO)) graph.addEdge(from, to, edge);
        loaded++;
    }
    return loaded;
}
