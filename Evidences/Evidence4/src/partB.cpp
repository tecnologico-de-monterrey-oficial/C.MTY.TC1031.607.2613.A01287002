// Parte B: carga del CSV y menú. Máquina de estados: ver attachments/stateMachine.md
// Los helpers (entrada, formato, orden, rutas) están en include/ui.h y include/cityTools.h.
#include <iostream>
#include <string>
#include "cityTools.h"
#include "csvLoader.h"

#ifdef _WIN32
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);  // acentos en pantalla y al leer nombres
    SetConsoleCP(CP_UTF8);
#endif
    const char* csvPath = "data/EuropeCities2026.csv";

    // -- Estado: Inicializar (B.1) --
    Graph graph;
    Carga carga = loadGraph(csvPath, graph);
    std::cout << "== Carga de " << csvPath << " ==\n";
    printLoadSummary(carga, graph);
    if (carga.rutas.empty()) {
        std::cerr << "No hay renglones válidos en " << csvPath << "\n";
        return 1;
    }

    // Con las ciudades ordenadas una sola vez, los vecinos quedan en orden alfabético
    size_t comparisons = 0;
    std::vector<Ciudad> sorted = sortedCities(graph, comparisons);
    graph.ordenarVecinos(toIndices(sorted));

    int option = 0;
    do {
        // -- Estado: Menú --
        do {
            std::cout << "\n===== Rutas en Europa =====\n"
                      << "  1. Ciudades en orden alfabético\n"
                      << "  2. Lista de adyacencias\n"
                      << "  3. Recorridos del grafo (BFS y DFS)\n"
                      << "  4. Rutas entre dos ciudades\n"
                      << "  5. Salir\n";
            std::string input;
            if (!readLine("Ingresa el número de la opción (1 a 5): ", input)) {
                option = 5;
                break;
            }
            option = (input.size() == 1 && input[0] >= '1' && input[0] <= '5') ? input[0] - '0' : 0;
            if (option == 0) std::cerr << "Opción inválida. Intenta de nuevo.\n";
        } while (option == 0);

        switch (option) {
        case 1: {
            // -- Estado: Ciudades en orden alfabético --
            std::cout << "\nAntes de ordenar, predice dónde quedarán estas ciudades.\n";
            std::vector<Ciudad> cities = sortedCities(graph, comparisons);
            askPrediction(graph, cities, "Málaga");
            askPrediction(graph, cities, "Östersund");

            std::vector<std::string> lines;
            for (const Ciudad& c : cities) lines.push_back(c.nombre);
            writeLines("output607-1.out", lines);
            std::cout << "Algoritmo: Heap Sort | ciudades: " << cities.size()
                      << " | comparaciones: " << comparisons << "\n";
            break;
        }
        case 2: {
            // -- Estado: Lista de adyacencias --
            std::vector<std::string> lines;
            for (const Ciudad& city : sorted) {
                std::string line = city.nombre + " -> ";
                const std::vector<Arista>& neighbors = graph.adj[city.idx];
                for (size_t i = 0; i < neighbors.size(); ++i) {
                    const Arista& e = neighbors[i];
                    line += (i ? ", " : "") + graph.nombres[e.destino] + " (" +
                            describeEdge(e, TREN) + " | " + describeEdge(e, CARRO) + ")";
                }
                if (neighbors.empty()) line += "(sin conexiones salientes)";
                lines.push_back(line);
                std::cout << line << "\n";
            }
            writeLines("output607-2.out", lines);
            graph.indice.printStats();
            break;
        }
        case 3: {
            // -- Estado: Recorridos (BFS y DFS) --
            int start = askCity(graph, "\nCiudad de inicio: ");
            if (start == -1) { option = 5; break; }

            std::vector<int> level;
            std::vector<int> bfs = graph.BFS(start, AMBOS, &level);
            std::vector<int> dfs = graph.DFS(start, AMBOS);
            std::vector<std::string> bfsLines, dfsLines;

            std::cout << "\nBFS desde " << graph.nombres[start] << " (nivel, ciudad):\n";
            for (int v : bfs) {
                std::cout << "  " << level[v] << "  " << graph.nombres[v] << "\n";
                bfsLines.push_back(graph.nombres[v]);
            }
            std::cout << "\nDFS desde " << graph.nombres[start] << " (orden, ciudad):\n";
            int order = 1;
            for (int v : dfs) {
                std::cout << "  " << order++ << "  " << graph.nombres[v] << "\n";
                dfsLines.push_back(graph.nombres[v]);
            }
            bfsLines.push_back(unreachable(graph, sorted, bfs));
            dfsLines.push_back(unreachable(graph, sorted, dfs));

            std::cout << "\n" << bfsLines.back() << "\n";
            writeLines("output607-3.out", bfsLines);
            writeLines("output607-4.out", dfsLines);
            break;
        }
        case 4: {
            // -- Estado: Rutas entre dos ciudades --
            int from = askCity(graph, "\nCiudad de origen: ");
            if (from == -1) { option = 5; break; }
            int to = askCity(graph, "Ciudad de destino: ");
            while (to == from) {
                std::cout << "  El origen y el destino son la misma ciudad.\n";
                to = askCity(graph, "Ciudad de destino: ");
            }
            if (to == -1) { option = 5; break; }

            std::string sameGuess = askPredictionText("Predicción: ¿la ruta más corta y la más rápida serán la misma? (s/n): ");
            std::string fasterGuess = askPredictionText("Predicción: ¿qué será más rápido, tren o carro?: ");

            std::cout << "\n" << graph.nombres[from] << " -> " << graph.nombres[to] << "\n";
            bool allSame = true, anyRoute = false;
            long long fastest[2] = {-1, -1};  // tiempo de la ruta más rápida por medio

            for (Medio medium : {TREN, CARRO}) {
                std::cout << "\n[" << (medium == TREN ? "Tren" : "Carro") << "]\n";
                Respuesta shortest = showRoute(graph, from, to, medium, KM);
                if (shortest.path.empty()) {
                    std::cout << "  No hay ruta en " << mediumName(medium) << " de "
                              << graph.nombres[from] << " a " << graph.nombres[to] << "\n";
                    continue;
                }
                anyRoute = true;
                Respuesta fast = showRoute(graph, from, to, medium, MIN);
                fastest[medium] = fast.totals.minutes;
                bool same = shortest.path == fast.path;
                allSame = allSame && same;
                std::cout << (same ? "  => La ruta más corta y la más rápida coinciden.\n"
                                   : "  => La ruta más corta y la más rápida son DIFERENTES.\n");
            }

            if (!anyRoute) break;  // sin ruta no hay nada que contrastar con la predicción
            std::cout << "\n== Tu predicción ==\n";
            if (!sameGuess.empty())
                std::cout << "  ¿Misma ruta corta y rápida?: dijiste '" << sameGuess << "', fue " << (allSame ? "s" : "n") << "\n";
            if (!fasterGuess.empty()) {
                if (fastest[TREN] < 0 || fastest[CARRO] < 0)
                    std::cout << "  Tren vs carro: no se pueden comparar (falta un medio).\n";
                else
                    std::cout << "  Más rápido: dijiste '" << fasterGuess << "', fue "
                              << (fastest[TREN] < fastest[CARRO] ? "tren" : fastest[TREN] > fastest[CARRO] ? "carro" : "empate") << "\n";
            }
            break;
        }
        default:
            break;
        }
    } while (option != 5);

    std::cout << "Hasta luego.\n";
    return 0;
}
