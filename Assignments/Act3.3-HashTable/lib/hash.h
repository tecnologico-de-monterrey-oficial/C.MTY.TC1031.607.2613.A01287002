#pragma once
#include <string>

// h(k) = número de la matrícula sin la letra A, mod m
// Ejemplo: A01287044 -> 1287044 mod 31 = 17
inline int hashMatricula(const std::string& matricula, int m) {
    return std::stoi(matricula.substr(1)) % m;
}
