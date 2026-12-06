#pragma once
#include <iostream>
#include <string>

struct Estadisticas {
    int n = 0;
    int m = 0;
    double alpha = 0;
    int vacias = 0;
    int colisiones = 0;
    int mayor = 0;     // lista más larga o bloque de casillas no VACIAS más largo
    int borradas = 0;  // solo sondeo lineal
    double promedio = 0;  // comparaciones o sondeos de una búsqueda exitosa
};

inline void imprimirEstadisticas(std::ostream& os, const Estadisticas& e) {
    os << "n = " << e.n << ", m = " << e.m << ", alpha = " << e.alpha << "\n"
       << "vacias = " << e.vacias << ", colisiones = " << e.colisiones
       << ", mayor = " << e.mayor << ", borradas = " << e.borradas << "\n"
       << "promedio de busqueda exitosa = " << e.promedio << "\n";
}
