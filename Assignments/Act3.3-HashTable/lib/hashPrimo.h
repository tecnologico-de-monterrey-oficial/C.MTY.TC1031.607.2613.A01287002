#pragma once
#include <cstdint>
#include <string>

const uint64_t PRIMO = 0x8A27A2E5CCDB8C5ULL; // Un primo generado con https://bigprimes.org/

inline int hashPrimo(const std::string& matricula, int m) {
    uint64_t numero = std::stoul(matricula.substr(1));
    uint64_t x = numero * PRIMO;
    return (x >> 32) % m;
}
