#pragma once
#include <iostream>
#include <vector>
#include <string>
#include "hash.h"
#include "estadisticas.h"

enum Estado { VACIA, OCUPADA, BORRADA };

struct Casilla {
    std::string matricula;
    Estado estado = VACIA;
    int h = 0;  // casilla a la que hashea la matrícula
};

struct ResultadoSondeo {
    int casilla;  // -1 si no se encontró
    int sondeos;
};

struct TablaSondeoLineal {
    int m;
    HashFn hash;
    bool sinLapidas = false;  // modo de prueba: eliminar deja la casilla VACIA
    std::vector<Casilla> table;

    TablaSondeoLineal(int m, HashFn hash = hashMatricula) : m(m), hash(hash), table(m) {}

    // Inserta la matrícula; se rechaza si ya existe o la tabla está llena
    ResultadoInsercion insertar(const std::string& matricula) {
        int index = hash(matricula, m);
        int libre = -1;
        int sondeos = 0;

        for (int count = 0; count < m; count++) {
            int pos = (index + count) % m;
            sondeos++;

            if (table[pos].estado == OCUPADA && table[pos].matricula == matricula) {
                return {false, -1, sondeos};
            }
            // Recordamos la primera BORRADA para reutilizarla, pero seguimos
            // buscando hasta una VACIA: si no, podríamos duplicar una matrícula
            // que está más adelante en el bloque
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
            return {false, -1, sondeos};
        }
        table[libre] = {matricula, OCUPADA, index};
        return {true, libre, sondeos};
    }

    // Regresa la casilla y cuántos sondeos hizo
    ResultadoSondeo buscar(const std::string& matricula) const {
        int index = hash(matricula, m);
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

    // Marca la casilla como BORRADA (o VACIA en modo sin lápidas)
    bool eliminar(const std::string& matricula) {
        int pos = buscar(matricula).casilla;
        if (pos == -1) {
            return false;
        }
        table[pos].estado = sinLapidas ? VACIA : BORRADA;
        return true;
    }

    // Crea una tabla de tamaño nuevoM y reinserta recorriendo de 0 a m-1.
    // Las lápidas no se copian. Si nuevoM < n, las que no caben se pierden.
    void rehash(int nuevoM) {
        TablaSondeoLineal nueva(nuevoM, hash);
        nueva.sinLapidas = sinLapidas;
        for (int i = 0; i < m; ++i) {
            if (table[i].estado == OCUPADA) {
                nueva.insertar(table[i].matricula);
            }
        }
        *this = nueva;
    }

    Estadisticas estadisticas() const {
        Estadisticas e;
        e.m = m;
        int suma = 0;
        int bloque = 0;  // shortcut: bloque lineal, no cuenta el que cruza de m-1 a 0
        for (int i = 0; i < m; ++i) {
            if (table[i].estado == VACIA) {
                e.vacias++;
                bloque = 0;
                continue;
            }
            bloque++;
            if (bloque > e.mayor) e.mayor = bloque;
            if (table[i].estado == BORRADA) {
                e.borradas++;
                continue;
            }
            e.n++;
            if (table[i].h != i) e.colisiones++;
            suma += buscar(table[i].matricula).sondeos;
        }
        e.alpha = (double)e.n / m;
        e.promedio = e.n ? (double)suma / e.n : 0;
        return e;
    }

    void imprimir(std::ostream& os = std::cout) const {
        for (int i = 0; i < m; ++i) {
            os << "[" << i << "] ";
            if (table[i].estado == OCUPADA) {
                os << table[i].matricula << " (h=" << table[i].h << ")";
            } else {
                os << (table[i].estado == VACIA ? "VACIA" : "BORRADA");
            }
            os << "\n";
        }
    }
};
