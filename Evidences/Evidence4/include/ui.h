#pragma once
// Entrada de usuario, formato de texto y escritura de archivos.
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include "graph.h"

inline const char* OUT_DIR = "out/";

inline std::string trim(const std::string& s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == std::string::npos) return "";
    return s.substr(a, s.find_last_not_of(" \t\r\n") - a + 1);
}

// Muestra el prompt y lee una línea. Regresa false si se cerró la entrada (Ctrl+Z / Ctrl+D).
inline bool readLine(const std::string& prompt, std::string& line) {
    std::cout << prompt;
    if (!std::getline(std::cin, line)) return false;
    line = trim(line);
    return true;
}

// Pide una ciudad hasta que exista en el grafo. Regresa su vértice, o -1 si se cerró la entrada.
inline int askCity(const Graph& graph, const std::string& prompt) {
    std::string name;
    while (readLine(prompt, name)) {
        if (name.empty()) { std::cout << "  El nombre no puede estar vacío.\n"; continue; }
        int v = graph.getVertexIndex(name);
        if (v != -1) return v;
        std::cout << "  La ciudad '" << name << "' no existe en el grafo.\n";
    }
    return -1;
}

// ---------------------------------------------------------------- formato

inline std::string formatTime(long long minutes) {
    std::string mm = std::to_string(minutes % 60);
    return std::to_string(minutes / 60) + ":" + (mm.size() < 2 ? "0" : "") + mm;
}

inline const char* mediumName(Medio m) { return m == TREN ? "tren" : "carro"; }

inline std::string describeEdge(const Arista& e, Medio m) {
    if (!e.existe(m)) return std::string(mediumName(m)) + " -";
    return std::string(mediumName(m)) + " " + formatTime(e.minutos[m]) + " " + std::to_string(e.km[m]) + " km";
}

// Escribe una línea por elemento en out/<fileName>.
inline void writeLines(const std::string& fileName, const std::vector<std::string>& lines) {
    std::filesystem::create_directories(OUT_DIR);
    std::ofstream file(OUT_DIR + fileName);
    for (const std::string& l : lines) file << l << "\n";
    std::cout << "Archivo generado: " << OUT_DIR << fileName << "\n";
}

// Pregunta de predicción: regresa la respuesta en minúsculas (vacía si se omite).
inline std::string askPredictionText(const std::string& question) {
    std::string answer;
    readLine(question, answer);
    for (char& c : answer) c = tolower((unsigned char)c);
    return answer;
}
