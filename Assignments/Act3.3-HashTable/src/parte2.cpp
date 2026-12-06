#include <filesystem>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>
#include "csv.h"
#include "listaEncadenada.h"
#include "sondeoLineal.h"
#include "hashPrimo.h"
#include "hashPolinomial.h"

int main() {
    const char* nombres[3] = {"h(k) = numero mod m", "Polinomial base 31 (con la A)", "Multiplicativa con primo"};
    const HashFn funciones[3] = {hashMatricula, hashPolinomial, hashPrimo};
    const int tamanos[2] = {31, 67};

    int option = 0;
    int opcionHash = 0;
    int m = 31;
    int nuevoM = 0;
    HashFn hash = hashMatricula;
    std::string matricula;
    std::vector<std::string> matriculas;
    Estadisticas e;
    Estadisticas s;

    // Lo que cada opcion produce se arma en estos streams; al final de la
    // iteracion se imprime en pantalla y se agrega a su archivo en out/
    std::ostringstream osEnc;
    std::ostringstream osSon;
    std::ostringstream osCmp;
    std::error_code error;
    std::filesystem::create_directories("out", error);
    std::ofstream outEnc("out/encadenamiento.out");
    std::ofstream outSon("out/sondeo.out");
    std::ofstream outCmp("out/funciones.out");

    // Las tres tablas siempre se modifican juntas; la ultima es la de prueba sin lapidas
    TablaEncadenamiento enc(m, hash);
    TablaSondeoLineal son(m, hash);
    TablaSondeoLineal sonSin(m, hash);
    sonSin.sinLapidas = true;

    while (true) {
        std::cout << "\n--- Menu Tablas Hash (m = " << enc.m << ") ---\n"
                  << "1. Cargar Students.csv\n"
                  << "2. Insertar una matricula\n"
                  << "3. Eliminar una matricula\n"
                  << "4. Buscar una matricula\n"
                  << "5. Imprimir las tablas\n"
                  << "6. Estadisticas\n"
                  << "7. Rehash\n"
                  << "8. Comparar funciones hash\n"
                  << "9. Salir\n"
                  << "Opcion: ";

        if (!(std::cin >> option)) {
            if (std::cin.eof()) return 0;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Entrada invalida.\n";
            continue;
        }

        // Las opciones 2, 3 y 4 piden una matricula; validamos antes de usarla
        if (option >= 2 && option <= 4) {
            std::cout << "Matricula (ej. A01287044): ";
            if (!(std::cin >> matricula)) return 0;
            if (matricula.size() < 2 || matricula.size() > 10 || matricula[0] != 'A' ||
                matricula.find_first_not_of("0123456789", 1) != std::string::npos) {
                std::cout << "Matricula invalida.\n";
                continue;
            }
        }

        osEnc.str("");
        osSon.str("");
        osCmp.str("");

        switch (option) {
            case 1: // Cargar el csv
                std::cout << "Funcion hash:\n1. h(k) = numero mod m\n2. Polinomial base 31 (con la A)\n"
                          << "3. Multiplicativa con primo\nElige: ";
                if (!(std::cin >> opcionHash) || opcionHash < 1 || opcionHash > 3) {
                    if (std::cin.eof()) return 0;
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "Opcion invalida.\n";
                    break;
                }
                hash = funciones[opcionHash - 1];

                std::cout << "Tamano de la tabla m: ";
                if (!(std::cin >> m) || m <= 0) {
                    if (std::cin.eof()) return 0;
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "Entrada invalida.\n";
                    break;
                }

                matriculas = cargarMatriculas("data/Students.csv");
                if (matriculas.empty()) {
                    std::cout << "No se pudo leer data/Students.csv.\n";
                    break;
                }
                enc = TablaEncadenamiento(m, hash);
                son = TablaSondeoLineal(m, hash);
                sonSin = TablaSondeoLineal(m, hash);
                sonSin.sinLapidas = true;
                for (const auto& x : matriculas) {
                    enc.insertar(x);
                    son.insertar(x);
                    sonSin.insertar(x);
                }
                osEnc << "=== Encadenamiento: carga de " << matriculas.size() << " matriculas, m = " << m
                      << ", " << nombres[opcionHash - 1] << " ===\n";
                osSon << "=== Sondeo lineal: carga de " << matriculas.size() << " matriculas, m = " << m
                      << ", " << nombres[opcionHash - 1] << " ===\n";
                break;

            case 2: { // Insertar
                ResultadoInsercion r = enc.insertar(matricula);
                osEnc << "=== Encadenamiento: insertar " << matricula << " ===\n"
                      << (r.insertada ? "insertada en la lista " + std::to_string(r.casilla) : "rechazada")
                      << ", " << r.costo << " comparaciones\n";
                r = son.insertar(matricula);
                sonSin.insertar(matricula);
                osSon << "=== Sondeo lineal: insertar " << matricula << " ===\n"
                      << (r.insertada ? "insertada en la casilla " + std::to_string(r.casilla) : "rechazada")
                      << ", " << r.costo << " sondeos\n";
                break;
            }

            case 3: // Eliminar
                osEnc << "=== Encadenamiento: eliminar " << matricula << " ===\n"
                      << (enc.eliminar(matricula) ? "eliminada" : "no estaba") << "\n";
                osSon << "=== Sondeo lineal: eliminar " << matricula << " ===\n"
                      << (son.eliminar(matricula) ? "marcada BORRADA" : "no estaba") << "\n";
                sonSin.eliminar(matricula);
                break;

            case 4: { // Buscar
                ResultadoEncadenamiento re = enc.buscar(matricula);
                ResultadoSondeo rs = son.buscar(matricula);
                ResultadoSondeo rsin = sonSin.buscar(matricula);
                osEnc << "=== Encadenamiento: buscar " << matricula << " ===\n"
                      << (re.encontrada ? "encontrada" : "NO encontrada")
                      << ", " << re.comparaciones << " comparaciones\n";
                osSon << "=== Sondeo lineal: buscar " << matricula << " ===\n"
                      << "con lapidas: "
                      << (rs.casilla != -1 ? "casilla " + std::to_string(rs.casilla) : "NO encontrada")
                      << ", " << rs.sondeos << " sondeos\n"
                      << "sin lapidas: "
                      << (rsin.casilla != -1 ? "casilla " + std::to_string(rsin.casilla) : "NO encontrada")
                      << ", " << rsin.sondeos << " sondeos\n";
                break;
            }

            case 5: // Imprimir
                osEnc << "=== Encadenamiento ===\n";
                enc.imprimir(osEnc);
                osSon << "=== Sondeo lineal ===\n";
                son.imprimir(osSon);
                osSon << "=== Sondeo lineal sin lapidas ===\n";
                sonSin.imprimir(osSon);
                break;

            case 6: // Estadisticas
                osEnc << "=== Encadenamiento: estadisticas ===\n";
                imprimirEstadisticas(osEnc, enc.estadisticas());
                osSon << "=== Sondeo lineal: estadisticas ===\n";
                imprimirEstadisticas(osSon, son.estadisticas());
                osSon << "=== Sondeo lineal sin lapidas: estadisticas ===\n";
                imprimirEstadisticas(osSon, sonSin.estadisticas());
                break;

            case 7: // Rehash
                std::cout << "Nuevo tamano de la tabla: ";
                if (!(std::cin >> nuevoM) || nuevoM <= 0) {
                    if (std::cin.eof()) return 0;
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "Entrada invalida.\n";
                    break;
                }
                enc.rehash(nuevoM);
                son.rehash(nuevoM);
                sonSin.rehash(nuevoM);
                osEnc << "=== Encadenamiento: rehash a m = " << nuevoM << " ===\n";
                osSon << "=== Sondeo lineal: rehash a m = " << nuevoM << " ===\n";
                break;

            case 8: // Comparar funciones hash (sin bajas) con m = 31 y m = 67
                matriculas = cargarMatriculas("data/Students.csv");
                if (matriculas.empty()) {
                    std::cout << "No se pudo leer data/Students.csv.\n";
                    break;
                }
                osCmp << "=== Comparacion de funciones hash ===\n"
                      << "Funcion | m | Vacias (enc / sondeo) | Lista mas larga | Bloque mas largo\n";
                for (int f = 0; f < 3; ++f) {
                    for (int t = 0; t < 2; ++t) {
                        TablaEncadenamiento encPrueba(tamanos[t], funciones[f]);
                        TablaSondeoLineal sonPrueba(tamanos[t], funciones[f]);
                        for (const auto& x : matriculas) {
                            encPrueba.insertar(x);
                            sonPrueba.insertar(x);
                        }
                        e = encPrueba.estadisticas();
                        s = sonPrueba.estadisticas();
                        osCmp << nombres[f] << " | " << tamanos[t] << " | " << e.vacias << " / " << s.vacias
                              << " | " << e.mayor << " | " << s.mayor << "\n";
                    }
                }
                break;

            case 9: // Salir
                std::cout << "Adios.\n";
                return 0;

            default:
                std::cout << "Opcion invalida.\n";
        }

        // Pantalla y archivos en out/
        std::cout << "\n" << osEnc.str() << osSon.str() << osCmp.str();
        if (!osEnc.str().empty()) outEnc << osEnc.str() << "\n";
        if (!osSon.str().empty()) outSon << osSon.str() << "\n";
        if (!osCmp.str().empty()) outCmp << osCmp.str() << "\n";
        outEnc.flush();
        outSon.flush();
        outCmp.flush();
    }
}
