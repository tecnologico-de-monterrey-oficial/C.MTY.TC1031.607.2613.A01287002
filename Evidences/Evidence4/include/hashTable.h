#pragma once
#include <iostream>
#include <list>
#include <string>
#include <vector>

// Normaliza el nombre: sin acentos (Latin-1 en UTF-8), minúsculas, sin espacios sobrantes.
// shortcut: solo cubre U+00C0..U+00FF; otros alfabetos pasan tal cual, ampliar si el CSV los trae.
inline std::string normalizar(const std::string& s) {
    static const char* MAPA = "AAAAAAACEEEEIIIIDNOOOOOxOUUUUYTsaaaaaaaceeeeiiiidnooooo/ouuuuyty";
    std::string r;
    for (size_t i = 0; i < s.size(); ++i) {
        unsigned char c = s[i];
        if (c == 0xC3 && i + 1 < s.size() && (unsigned char)s[i + 1] >= 0x80) c = MAPA[(unsigned char)s[++i] - 0x80];
        if (c >= 'A' && c <= 'Z') c += 'a' - 'A';
        if (c == ' ' && (r.empty() || r.back() == ' ')) continue;
        r += (char)c;
    }
    if (!r.empty() && r.back() == ' ') r.pop_back();
    return r;
}

struct ResultadoBusqueda {
    bool encontrada;
    int valor;          // índice del vértice, -1 si no está
    int comparaciones;
};

struct EstadisticasHash {
    int m, n;
    double alpha;
    int vacias, mayor, rehashes;
    double promedio;  // comparaciones promedio de una búsqueda exitosa
};

using FuncionHash = int (*)(const std::string&, int);

// Encadenamiento (Act 3.3): clave = nombre normalizado, valor = índice del vértice.
struct HashTable {
    int m = 11, n = 0, rehashes = 0;
    std::vector<std::list<std::pair<std::string, int>>> table;
    FuncionHash fn = &HashTable::hash;   // se puede cambiar para el experimento B.3

    HashTable() : table(m) {}

    // Polinomial base 31, Horner, mod m en cada paso
    static int hash(const std::string& k, int m) {
        long long h = 0;
        for (unsigned char c : k) h = (h * 31 + c) % m;
        return (int)h;
    }

    // Función mala a propósito: código del primer carácter mod m
    static int primerCaracter(const std::string& k, int m) {
        return k.empty() ? 0 : (unsigned char)k[0] % m;
    }

    static bool esPrimo(int x) {
        if (x < 2) return false;
        for (int d = 2; d * d <= x; ++d) if (x % d == 0) return false;
        return true;
    }

    static int siguientePrimo(int x) { while (!esPrimo(x)) ++x; return x; }

    ResultadoBusqueda search(const std::string& key) const {
        int comparaciones = 0;
        for (const auto& p : table[fn(key, m)]) {
            comparaciones++;
            if (p.first == key) return {true, p.second, comparaciones};
        }
        return {false, -1, comparaciones};
    }

    // Rechaza claves repetidas
    bool insert(const std::string& key, int value) {
        if (search(key).encontrada) return false;
        table[fn(key, m)].push_back({key, value});
        n++;
        if ((double)n / m > 0.75) rehash(siguientePrimo(2 * m));
        return true;
    }

    void rehash(int nuevoM) {
        std::vector<std::list<std::pair<std::string, int>>> nueva(nuevoM);
        for (const auto& lista : table)
            for (const auto& p : lista) nueva[fn(p.first, nuevoM)].push_back(p);
        table = std::move(nueva);
        m = nuevoM;
        rehashes++;
    }

    EstadisticasHash stats() const {
        EstadisticasHash e{m, n, (double)n / m, 0, 0, rehashes, 0};
        long long suma = 0;  // el k-ésimo elemento de una lista cuesta k comparaciones
        for (const auto& l : table) {
            if (l.empty()) e.vacias++;
            if ((int)l.size() > e.mayor) e.mayor = l.size();
            suma += (long long)l.size() * (l.size() + 1) / 2;
        }
        e.promedio = n ? (double)suma / n : 0;
        return e;
    }

    void printStats(std::ostream& os = std::cout) const {
        EstadisticasHash e = stats();
        os << "m = " << e.m << ", n = " << e.n << ", alpha = " << e.alpha
           << ", casillas vacias = " << e.vacias << ", lista mas larga = " << e.mayor
           << ", rehashes = " << e.rehashes << "\n";
    }
};
