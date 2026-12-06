#pragma once
#include <iostream>
#include <vector>
#include <string>
#include "hash.h"

enum Estado { VACIA, OCUPADA, BORRADA };

struct Casilla {
    std::string matricula;
    Estado estado = VACIA;
};

struct ResultadoSondeo {
    int casilla;  // -1 si no se encontró
    int sondeos;
};

struct TablaSondeoLineal {
    int m;
    std::vector<Casilla> table;

    TablaSondeoLineal(int m) : m(m), table(m) {}

    // Inserta la matrícula; regresa false si ya existe o la tabla está llena
    bool insertar(const std::string& matricula) {
        int index = hashMatricula(matricula, m);
        int libre = -1;

        for (int count = 0; count < m; count++) {
            int pos = (index + count) % m;

            if (table[pos].estado == OCUPADA && table[pos].matricula == matricula) {
                return false;
            }
            // Recordamos la primera BORRADA para reutilizarla
            if (table[pos].estado == BORRADA && libre == -1) {
                libre = pos;
            }
            // Una VACIA corta la búsqueda: la matrícula no está más adelante
            if (table[pos].estado == VACIA) {
                if (libre == -1) libre = pos;
                break;
            }
        }

        if (libre == -1) {
            return false;
        }
        table[libre] = {matricula, OCUPADA};
        return true;
    }

    // Regresa la casilla y cuántos sondeos hizo
    ResultadoSondeo buscar(const std::string& matricula) const {
        int index = hashMatricula(matricula, m);
        int sondeos = 0;

        for (int count = 0; count < m; count++) {
            int pos = (index + count) % m;
            sondeos++;

            if (table[pos].estado == VACIA) {
                return {-1, sondeos};
            }
            if (table[pos].estado == OCUPADA && table[pos].matricula == matricula) {
                return {pos, sondeos};
            }
        }
        return {-1, sondeos};
    }

    void imprimir() const {
        for (int i = 0; i < m; ++i) {
            std::cout << i << ": ";
            if (table[i].estado == OCUPADA) {
                std::cout << table[i].matricula;
            } else {
                std::cout << (table[i].estado == VACIA ? "VACIA" : "BORRADA");
            }
            std::cout << "\n";
        }
    }
};
