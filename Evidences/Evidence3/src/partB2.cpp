#include <chrono>
#include <cmath>
#include <filesystem>
#include <format>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include "binaryHeap.h"
#include "BST.h"
#include "serializer.h"

// Par (IP, registros) para el top 10: gana el de mas registros; en empate, la IP menor
struct IPCount {
    uint32_t ip;
    size_t count;

    bool operator>(const IPCount &other) const {
        return count != other.count ? count > other.count : ip < other.ip;
    }
};

int main() {
    const char *monthNames[12] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun",
                                  "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
    const char *predictions[4] = {"~ igual", "~ el doble", "~ un poco mas del doble", "~ cuatro veces"};
    const std::string filename = "data/log607-3.json";

    // -- Carga del archivo --
    std::vector<LogEntry> entries;
    try {
        entries = JSONParser::readFile(filename);
    } catch (const std::exception &e) {
        std::cerr << e.what() << std::endl;
        return 1;
    }
    if (entries.empty()) {
        std::cerr << "No hay registros validos en " << filename << std::endl;
        return 1;
    }

    // El BST se construye con el orden original del archivo (insertarlo ya ordenado lo degeneraria a lista)
    BST tree;
    for (const LogEntry &entry : entries) tree.insert(entry.ip);

    std::cout << "Se cargaron " << entries.size() << " registros validos de " << filename
              << " (" << tree.size() << " IPs distintas)." << std::endl;

    int option = 0;
    do {
        // -- Menu --
        do {
            std::cout << std::endl;
            std::cout << "Que deseas hacer?" << std::endl;
            std::cout << "  1. Ordenar de mayor a menor (MaxHeap)" << std::endl;
            std::cout << "  2. Ordenar de menor a mayor (MinHeap)" << std::endl;
            std::cout << "  3. Top 10 de IPs con mas registros" << std::endl;
            std::cout << "  4. Busqueda por IP (BST)" << std::endl;
            std::cout << "  5. Salir" << std::endl;
            std::cout << "Ingresa el numero de la opcion (1 a 5): ";

            std::string input;
            if (!std::getline(std::cin, input)) {
                option = 5;
                break;
            }
            input.erase(0, input.find_first_not_of(" \t\r"));
            input.erase(input.find_last_not_of(" \t\r") + 1);
            option = (input.size() == 1 && input[0] >= '1' && input[0] <= '5') ? input[0] - '0' : 0;
            std::cout << std::endl;

            if (option == 0) {
                std::cerr << "Opcion invalida. Intenta de nuevo." << std::endl;
            }
        } while (option == 0);

        switch (option) {
        case 1:
        case 2: {
            // -- Ordenamiento con heap --
            const bool minHeap = option == 2;
            const char *heapName = minHeap ? "MinHeap" : "MaxHeap";

            int prediction = 0;
            do {
                std::cout << "Prediccion: si el archivo tuviera el doble de registros, "
                          << "como creceria el numero de comparaciones?" << std::endl;
                for (int i = 0; i < 4; ++i) {
                    std::cout << "  " << i + 1 << ". " << predictions[i] << std::endl;
                }
                std::cout << "Ingresa el numero de tu prediccion (1 a 4): ";

                std::string input;
                if (!std::getline(std::cin, input)) return 0;
                input.erase(0, input.find_first_not_of(" \t\r"));
                input.erase(input.find_last_not_of(" \t\r") + 1);
                prediction = (input.size() == 1 && input[0] >= '1' && input[0] <= '4') ? input[0] - '0' : 0;
                std::cout << std::endl;

                if (prediction == 0) {
                    std::cerr << "Prediccion invalida. Intenta de nuevo.\n" << std::endl;
                }
            } while (prediction == 0);

            std::cout << "Ordenando " << entries.size() << " registros por IP y fecha con " << heapName
                      << "..." << std::endl;

            BinaryHeap<LogEntry> heap(minHeap);
            std::vector<LogEntry> sorted;
            sorted.reserve(entries.size());

            std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now();
            for (const LogEntry &entry : entries) heap.push(entry);
            const size_t heapHeight = heap.height();
            while (!heap.isEmpty()) {
                sorted.push_back(heap.top());
                heap.pop();
            }
            std::chrono::steady_clock::time_point end = std::chrono::steady_clock::now();
            std::chrono::duration<double, std::milli> elapsed = end - start;

            // Mismo proceso con cada registro duplicado (2n), solo para contar comparaciones
            BinaryHeap<LogEntry> doubled(minHeap);
            for (int copy = 0; copy < 2; ++copy) {
                for (const LogEntry &entry : entries) doubled.push(entry);
            }
            while (!doubled.isEmpty()) doubled.pop();

            // Con un solo registro no hay comparaciones, por lo que se considera "igual"
            const double ratio = heap.comparisons == 0
                ? 1.0
                : static_cast<double>(doubled.comparisons) / static_cast<double>(heap.comparisons);
            // Cortes: <1.5 igual, <=2.02 el doble, <3 un poco mas del doble, resto cuatro veces
            const int observed = ratio < 1.5 ? 1 : ratio <= 2.02 ? 2 : ratio < 3.0 ? 3 : 4;

            const std::string outputFilename = std::format("out/output607-{}.out", option);
            std::error_code error;
            std::filesystem::create_directories("out", error);
            std::ofstream outFile(outputFilename);
            for (const LogEntry &entry : sorted) {
                DayTime dt = u64ToDayTime(entry.daytime);
                outFile << std::format("{} {:02} {:04} {:02}:{:02}:{:02} {} {}\n",
                    monthNames[dt.month - 1], +dt.day, +dt.year, +dt.hour, +dt.minute, +dt.second,
                    JSONParser::ipToString(entry.ip), entry.message);
            }
            outFile.close();
            if (!outFile) {
                std::cerr << "No se pudo escribir el archivo: " << outputFilename << std::endl;
            } else {
                std::cout << "Resultado guardado en " << outputFilename << std::endl;
            }

            std::cout << std::endl;
            std::cout << std::format("Tiempo de ejecucion : {:.2f} ms\n", elapsed.count());
            std::cout << std::format("Comparaciones       : {}\n", heap.comparisons);
            std::cout << std::format("Altura del heap     : {}\n", heapHeight);
            std::cout << std::format("Comparaciones con 2n: {} ({:.3f} veces)\n", doubled.comparisons, ratio);
            std::cout << std::format("Tu prediccion       : {}\n", predictions[prediction - 1]);
            std::cout << std::format("Resultado observado : {}\n", predictions[observed - 1]);
            std::cout << (prediction == observed ? "El resultado coincidio con tu prediccion."
                                                 : "El resultado no coincidio con tu prediccion.")
                      << std::endl;
            break;
        }
        case 3: {
            // -- Top 10 de IPs --
            BinaryHeap<IPCount> ranking;
            for (const auto &[ip, count] : tree.inorder()) ranking.push({ip, count});

            std::cout << "Top 10 de IPs con mas registros" << std::endl;
            std::cout << std::format("{:<7}{:<18}{}\n", "Lugar", "IP", "Registros");

            size_t lastCount = 0;
            for (int place = 1; place <= 10 && !ranking.isEmpty(); ++place) {
                const IPCount current = ranking.top();
                ranking.pop();
                lastCount = current.count;
                std::cout << std::format("{:<7}{:<18}{}\n", place, JSONParser::ipToString(current.ip), current.count);
            }

            size_t ties = 0;
            while (!ranking.isEmpty() && ranking.top().count == lastCount) {
                ranking.pop();
                ties++;
            }
            if (ties > 0) {
                std::cout << std::format("\nHay {} {} mas con {} registros fuera del top 10.\n",
                    ties, ties == 1 ? "IP" : "IPs", lastCount);
            }
            break;
        }
        case 4: {
            // -- Busqueda por IP --
            std::string ipInput;
            bool validIP = false;
            do {
                std::cout << "Ingresa la IP a buscar (vacio para regresar al menu): ";
                if (!std::getline(std::cin, ipInput)) return 0;
                ipInput.erase(0, ipInput.find_first_not_of(" \t\r"));
                ipInput.erase(ipInput.find_last_not_of(" \t\r") + 1);
                if (ipInput.empty()) break;

                std::istringstream ipStream(ipInput);
                std::string part;
                int octets = 0;
                validIP = ipInput.back() != '.';
                while (validIP && std::getline(ipStream, part, '.')) {
                    if (octets == 4 || part.empty() || part.size() > 3 ||
                        part.find_first_not_of("0123456789") != std::string::npos || std::stoi(part) > 255) {
                        validIP = false;
                    } else {
                        octets++;
                    }
                }
                validIP = validIP && octets == 4;

                if (!validIP) {
                    std::cerr << "IP mal escrita. Usa el formato a.b.c.d con valores de 0 a 255." << std::endl;
                }
            } while (!validIP);
            if (!validIP) break;

            const BST::SearchResult result = tree.search(JSONParser::parseIP(ipInput));
            const size_t optimal = static_cast<size_t>(std::ceil(std::log2(static_cast<double>(tree.size()))));
            const size_t treeHeight = tree.height();

            std::cout << std::endl;
            if (result.count == 0) {
                std::cout << "No hay registros para la IP " << ipInput << std::endl;
            } else {
                std::cout << std::format("La IP {} aparece {} veces en el archivo.\n", ipInput, result.count);
            }
            std::cout << std::format("Comparaciones de la busqueda: {}\n", result.comparisons);
            std::cout << std::format("Altura actual del BST       : {}\n", treeHeight);
            std::cout << std::format("ceil(log2 n), con n = {}  : {}\n", tree.size(), optimal);
            if (optimal > 0) {
                std::cout << std::format("La altura es {:.2f} veces ceil(log2 n).\n",
                    static_cast<double>(treeHeight) / static_cast<double>(optimal));
            }
            break;
        }
        case 5:
            std::cout << "Fin de la ejecución." << std::endl;
            break;
        }
    } while (option != 5);

    return 0;
}
