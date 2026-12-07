#pragma once
#include <string>
#include <vector>
#include "binaryHeap.h"

// Ciudad con su clave normalizada. Orden: nombre normalizado; en empate, nombre original.
struct Ciudad {
    std::string clave;   // "malaga"
    std::string nombre;  // "Málaga"
    int idx;             // vértice en el grafo

    bool operator>(const Ciudad& o) const {
        return clave != o.clave ? clave > o.clave : nombre > o.nombre;
    }
};

// Heap Sort (BinaryHeap de la Evidencia 3). Deja `v` en orden ascendente y regresa
// el número de comparaciones entre ciudades.
inline size_t ordenarCiudades(std::vector<Ciudad>& v) {
    BinaryHeap<Ciudad> heap;
    for (const Ciudad& c : v) heap.push(c);
    for (size_t i = v.size(); i-- > 0;) {
        v[i] = heap.top();   // el mayor va al final
        heap.pop();
    }
    return heap.comparisons;
}
