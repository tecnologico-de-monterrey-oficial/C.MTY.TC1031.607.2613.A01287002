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
    const std::vector<std::string> bajas = {"A01287161", "A01287044", "A00844802"};
    const std::vector<std::string> busquedas = {"A01724225", "A00846007", "A00844457", "A00845422", "A00843645", "A01287161"};
    const std::vector<std::string> altas = {"A00846007", "A01700026", "A01287161", "A01700009"};
    const char* nombres[3] = {"h(k) = numero mod m", "Polinomial base 31 (con la A)", "Multiplicativa con primo"};
    const HashFn funciones[3] = {hashMatricula, hashPolinomial, hashPrimo};
    const int tamanos[2] = {31, 67};
    const std::string filename = "data/Students.csv";

    int prediccion = 0;
    int fallan = 0;
    std::string input;
    Estadisticas e;
    Estadisticas s;

    // -- Carga del archivo --
    std::vector<std::string> matriculas = cargarMatriculas(filename);
    if (matriculas.empty()) {
        std::cerr << "No se pudo leer " << filename << std::endl;
        return 1;
    }

    // Lo que produce cada paso se arma en estos streams; al final del paso se
    // imprime en pantalla y se guarda en su archivo en out/
    std::ostringstream osEnc;
    std::ostringstream osSon;
    std::ostringstream osCmp;
    std::error_code error;
    std::filesystem::create_directories("out", error);
    std::ofstream outEnc("out/encadenamiento.out");
    std::ofstream outSon("out/sondeo.out");
    std::ofstream outCmp("out/funciones.out");

    // Las tres tablas siempre se modifican juntas; la ultima es la de prueba sin lapidas
    TablaEncadenamiento enc(31);
    TablaSondeoLineal son(31);
    TablaSondeoLineal sonSin(31);
    sonSin.sinLapidas = true;

    for (int paso = 1; paso <= 7; ++paso) {
        osEnc.str("");
        osSon.str("");
        osCmp.str("");

        switch (paso) {
            case 1: // Cargar Students.csv con m = 31
                std::cout << "Prediccion: cual tendra peor promedio de busqueda?\n"
                          << "1. Encadenamiento\n2. Sondeo lineal\nElige: ";
                while (!(std::cin >> prediccion) || prediccion < 1 || prediccion > 2) {
                    if (std::cin.eof()) return 0;
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "Opcion invalida.\nElige: ";
                }

                for (const auto& x : matriculas) {
                    enc.insertar(x);
                    son.insertar(x);
                    sonSin.insertar(x);
                }
                e = enc.estadisticas();
                s = son.estadisticas();

                osEnc << "=== Paso 1: carga con m = 31 ===\n";
                enc.imprimir(osEnc);
                imprimirEstadisticas(osEnc, e);
                osSon << "=== Paso 1: carga con m = 31 ===\n";
                son.imprimir(osSon);
                imprimirEstadisticas(osSon, s);

                osSon << "Tu prediccion: " << (prediccion == 1 ? "encadenamiento" : "sondeo lineal") << "\n"
                      << "Resultado observado: "
                      << (e.promedio > s.promedio ? "encadenamiento" : "sondeo lineal") << " ("
                      << e.promedio << " contra " << s.promedio << ")\n";
                break;

            case 2: // Bajas
                osEnc << "=== Paso 2: bajas ===\n";
                osSon << "=== Paso 2: bajas ===\n";
                for (const auto& x : bajas) {
                    osEnc << "eliminar " << x << ": " << (enc.eliminar(x) ? "ok" : "no estaba") << "\n";
                    osSon << "eliminar " << x << ": " << (son.eliminar(x) ? "ok" : "no estaba") << "\n";
                    sonSin.eliminar(x);
                }
                enc.imprimir(osEnc);
                son.imprimir(osSon);
                break;

            case 3: // Busquedas
                std::cout << "Prediccion: cuantas de las 6 busquedas fallan sin lapidas?\nElige (0 a 6): ";
                while (!(std::cin >> prediccion) || prediccion < 0 || prediccion > 6) {
                    if (std::cin.eof()) return 0;
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "Opcion invalida.\nElige (0 a 6): ";
                }

                osEnc << "=== Paso 3: busquedas ===\n";
                osSon << "=== Paso 3: busquedas (con lapidas | sin lapidas) ===\n";
                fallan = 0;
                for (const auto& x : busquedas) {
                    ResultadoEncadenamiento re = enc.buscar(x);
                    ResultadoSondeo rs = son.buscar(x);
                    ResultadoSondeo rsin = sonSin.buscar(x);
                    // Falla sin lapidas: la matricula esta en la tabla pero el modo de prueba no la encuentra
                    if (rs.casilla != -1 && rsin.casilla == -1) fallan++;
                    osEnc << x << ": " << (re.encontrada ? "encontrada" : "NO encontrada")
                          << ", " << re.comparaciones << " comparaciones\n";
                    osSon << x << ": "
                          << (rs.casilla != -1 ? "casilla " + std::to_string(rs.casilla) : "NO encontrada")
                          << ", " << rs.sondeos << " sondeos | "
                          << (rsin.casilla != -1 ? "casilla " + std::to_string(rsin.casilla) : "NO encontrada")
                          << ", " << rsin.sondeos << " sondeos\n";
                }
                osSon << "Tu prediccion: " << prediccion << "\n"
                      << "Fallan sin lapidas: " << fallan << "\n";
                break;

            case 4: // Altas
                osEnc << "=== Paso 4: altas ===\n";
                osSon << "=== Paso 4: altas ===\n";
                for (const auto& x : altas) {
                    ResultadoInsercion re = enc.insertar(x);
                    ResultadoInsercion rs = son.insertar(x);
                    osEnc << x << ": "
                          << (re.insertada ? "insertada en la lista " + std::to_string(re.casilla) : "rechazada")
                          << ", " << re.costo << " comparaciones\n";
                    osSon << x << ": "
                          << (rs.insertada ? "insertada en la casilla " + std::to_string(rs.casilla) : "rechazada")
                          << ", " << rs.costo << " sondeos\n";
                }
                break;

            case 5: // Estadisticas
                osEnc << "=== Paso 5: estadisticas ===\n";
                imprimirEstadisticas(osEnc, enc.estadisticas());
                osSon << "=== Paso 5: estadisticas ===\n";
                imprimirEstadisticas(osSon, son.estadisticas());
                break;

            case 6: // Rehash a m = 67
                enc.rehash(67);
                son.rehash(67);
                osEnc << "=== Paso 6: rehash a m = 67 ===\n";
                enc.imprimir(osEnc);
                imprimirEstadisticas(osEnc, enc.estadisticas());
                osSon << "=== Paso 6: rehash a m = 67 ===\n";
                son.imprimir(osSon);
                imprimirEstadisticas(osSon, son.estadisticas());
                break;

            case 7: // Comparacion de funciones hash (sin bajas)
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
        }

        // Pantalla y archivos en out/
        std::cout << "\n" << osEnc.str() << osSon.str() << osCmp.str();
        outEnc << osEnc.str() << "\n";
        outSon << osSon.str() << "\n";
        outCmp << osCmp.str() << "\n";
    }

    return 0;
}
