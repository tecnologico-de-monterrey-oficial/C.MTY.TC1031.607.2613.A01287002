#include "csv.h"
#include "listaEncadenada.h"
#include "sondeoLineal.h"

int main(int argc, char* argv[]) {
    const int m = 31;
    auto matriculas = cargarMatriculas(argc > 1 ? argv[1] : "data/Students.csv");
    if (matriculas.empty()) {
        std::cerr << "No se pudo leer el archivo\n";
        return 1;
    }

    TablaEncadenamiento encadenamiento(m);
    TablaSondeoLineal sondeo(m);

    for (const auto& matricula : matriculas) {
        encadenamiento.insertar(matricula);
        sondeo.insertar(matricula);
    }

    std::cout << "=== Encadenamiento ===\n";
    encadenamiento.imprimir();
    std::cout << "\n=== Sondeo lineal ===\n";
    sondeo.imprimir();
    return 0;
}
