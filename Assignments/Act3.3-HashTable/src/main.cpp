#include <fstream>
#include "listaEncadenada.h"
#include "sondeoLineal.h"

int main(int argc, char* argv[]) {
    const int m = 31;
    std::ifstream file(argc > 1 ? argv[1] : "data/Students.csv");
    if (!file) {
        std::cerr << "No se pudo abrir el archivo\n";
        return 1;
    }

    TablaEncadenamiento encadenamiento(m);
    TablaSondeoLineal sondeo(m);

    std::string line;
    while (std::getline(file, line)) {
        // Limpiamos basura antes de la A (ej. "wA01771338") y el \r de Windows
        size_t a = line.find('A');
        if (a == std::string::npos) continue;
        std::string matricula = line.substr(a);
        while (!matricula.empty() && !isdigit(matricula.back())) matricula.pop_back();

        encadenamiento.insertar(matricula);
        sondeo.insertar(matricula);
    }

    std::cout << "=== Encadenamiento ===\n";
    encadenamiento.imprimir();
    std::cout << "\n=== Sondeo lineal ===\n";
    sondeo.imprimir();
    return 0;
}
