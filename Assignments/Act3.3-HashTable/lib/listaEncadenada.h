#pragma once
#include <iostream>
#include <vector>
#include <list>
#include <string>
#include "hash.h"
#include "estadisticas.h"

struct ResultadoEncadenamiento {
    bool encontrada;
    int comparaciones;
};

struct TablaEncadenamiento {
    int m;
    HashFn hash;
    std::vector<std::list<std::string>> table;

    TablaEncadenamiento(int m, HashFn hash = hashMatricula) : m(m), hash(hash), table(m) {}

    // Inserta la matrícula; se rechaza si ya existe
    ResultadoInsercion insertar(const std::string& matricula) {
        int index = hash(matricula, m);
        auto& chain = table[index];
        int comparaciones = 0;

        // Rechazamos matrículas repetidas
        for (const auto& item : chain) {
            comparaciones++;
            if (item == matricula) {
                return {false, -1, comparaciones};
            }
        }

        chain.push_back(matricula);
        return {true, index, comparaciones};
    }

    // Regresa si la encontró y cuántas comparaciones hizo
    ResultadoEncadenamiento buscar(const std::string& matricula) const {
        const auto& chain = table[hash(matricula, m)];
        int comparaciones = 0;

        for (const auto& item : chain) {
            comparaciones++;
            if (item == matricula) {
                return {true, comparaciones};
            }
        }
        return {false, comparaciones};
    }

    // Quita la matrícula de su lista; regresa false si no estaba
    bool eliminar(const std::string& matricula) {
        auto& chain = table[hash(matricula, m)];

        for (auto it = chain.begin(); it != chain.end(); ++it) {
            if (*it == matricula) {
                chain.erase(it);
                return true;
            }
        }
        return false;
    }

    // Crea una tabla de tamaño nuevoM y reinserta recorriendo de 0 a m-1
    void rehash(int nuevoM) {
        TablaEncadenamiento nueva(nuevoM, hash);
        for (int i = 0; i < m; ++i) {
            for (const auto& item : table[i]) {
                nueva.insertar(item);
            }
        }
        *this = nueva;
    }

    Estadisticas estadisticas() const {
        Estadisticas e;
        e.m = m;
        int suma = 0;  // suma de comparaciones de buscar cada matrícula
        for (int i = 0; i < m; ++i) {
            int len = table[i].size();
            e.n += len;
            if (len == 0) e.vacias++;
            if (len > e.mayor) e.mayor = len;
            suma += len * (len + 1) / 2;  // el k-ésimo de la lista cuesta k
        }
        e.alpha = (double)e.n / m;
        // Colisión: matrícula que cae en una lista que ya tenía otra
        e.colisiones = e.n - (m - e.vacias);
        e.promedio = e.n ? (double)suma / e.n : 0;
        return e;
    }

    void imprimir(std::ostream& os = std::cout) const {
        for (int i = 0; i < m; ++i) {
            os << "[" << i << "] ";
            if (table[i].empty()) {
                os << "-";
            }
            bool primero = true;
            for (const auto& item : table[i]) {
                if (!primero) os << " -> ";
                os << item;
                primero = false;
            }
            os << "\n";
        }
    }
};
