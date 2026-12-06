#pragma once
#include <string>

// Toda función hash recibe la matrícula y el tamaño de la tabla
using HashFn = int (*)(const std::string&, int);

// h(k) = número de la matrícula sin la letra A, mod m
// Ejemplo: A01287044 -> 1287044 mod 31 = 17
inline int hashMatricula(const std::string& matricula, int m) {
    return std::stoi(matricula.substr(1)) % m;
}

// Resultado de insertar: si se insertó, en qué casilla (o lista) y cuánto costó
struct ResultadoInsercion {
    bool insertada;
    int casilla;  // -1 si se rechazó
    int costo;    // comparaciones (encadenamiento) o sondeos (sondeo lineal)
};
