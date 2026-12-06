#pragma once
#include <string>

// Polinomial base 31 sobre todos los caracteres (incluida la A)
inline int hashPolinomial(const std::string& matricula, int m) {
    int h = 0;
    for (char c : matricula) {
        h = (h * 31 + c) % m;
    }
    return h;
}
