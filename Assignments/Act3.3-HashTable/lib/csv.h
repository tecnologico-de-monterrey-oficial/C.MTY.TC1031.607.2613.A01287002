#pragma once
#include <fstream>
#include <string>
#include <vector>

// Lee las matrículas en el orden del archivo
inline std::vector<std::string> cargarMatriculas(const std::string& path) {
    std::vector<std::string> matriculas;
    std::ifstream file(path);
    std::string line;
    while (std::getline(file, line)) {
        // Limpiamos basura antes de la A (ej. "wA01771338") y el \r de Windows
        size_t a = line.find('A');
        if (a == std::string::npos) continue;
        std::string matricula = line.substr(a);
        while (!matricula.empty() && !isdigit(matricula.back())) matricula.pop_back();
        matriculas.push_back(matricula);
    }
    return matriculas;
}
