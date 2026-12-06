#pragma once
#include <iostream>
#include <vector>
#include <list>
#include <string>
#include "hash.h"

struct ResultadoEncadenamiento {
    bool encontrada;
    int comparaciones;
};

struct TablaEncadenamiento {
    int m;
    std::vector<std::list<std::string>> table;

    TablaEncadenamiento(int m) : m(m), table(m) {}

    // Inserta la matrícula; regresa false si ya existe
    bool insertar(const std::string& matricula) {
        auto& chain = table[hashMatricula(matricula, m)];

        // Rechazamos matrículas repetidas
        for (const auto& item : chain) {
            if (item == matricula) {
                return false;
            }
        }

        chain.push_back(matricula);
        return true;
    }

    // Regresa si la encontró y cuántas comparaciones hizo
    ResultadoEncadenamiento buscar(const std::string& matricula) const {
        const auto& chain = table[hashMatricula(matricula, m)];
        int comparaciones = 0;

        for (const auto& item : chain) {
            comparaciones++;
            if (item == matricula) {
                return {true, comparaciones};
            }
        }
        return {false, comparaciones};
    }

    void imprimir() const {
        for (int i = 0; i < m; ++i) {
            std::cout << i << ": ";
            for (const auto& item : table[i]) {
                std::cout << item << " -> ";
            }
            std::cout << "NULL\n";
        }
    }
};
