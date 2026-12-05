#include <iostream>
#include <limits>
#include <vector>
#include "lib/maxHeap.h"
#include "lib/minHeap.h"

int main() {
    bool useMax = true;
    int type = 0;
    int option = 0;
    int value = 0;
    int n = 0;
    int i = 0;
    std::vector<int> values;
    MaxHeap<int> maxH;
    MinHeap<int> minH;

    // Elegir el tipo de heap
    while (true) {
        std::cout << "Tipo de heap:\n1. MaxHeap\n2. MinHeap\nElige: ";
        if (!(std::cin >> type)) {
            if (std::cin.eof()) return 0;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Entrada invalida.\n";
            continue;
        }
        switch (type) {
            case 1: useMax = true; break;
            case 2: useMax = false; break;
            default:
                std::cout << "Opcion invalida.\n";
                continue;
        }
        break;
    }

    while (true) {
        std::cout << "\n--- Menu " << (useMax ? "MaxHeap" : "MinHeap") << " ---\n"
                  << "1. Insertar valor\n"
                  << "2. Eliminar el tope\n"
                  << "3. Consultar el tope\n"
                  << "4. Verificar si esta vacio\n"
                  << "5. Obtener el tamano\n"
                  << "6. HeapSort (ascendente y descendente)\n"
                  << "7. Salir\n"
                  << "Opcion: ";

        if (!(std::cin >> option)) {
            if (std::cin.eof()) return 0;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Entrada invalida.\n";
            continue;
        }

        switch (option) {
            case 1: // Insertar
                std::cout << "Valor a insertar: ";
                if (!(std::cin >> value)) {
                    if (std::cin.eof()) return 0;
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "Entrada invalida.\n";
                    break;
                }
                switch (useMax) {
                    case true:  maxH.push(value); break;
                    case false: minH.push(value); break;
                }
                std::cout << "Insertado.\n";
                break;

            case 2: // Eliminar el tope
                switch (useMax) {
                    case true:
                        if (maxH.empty()) {
                            std::cout << "El heap esta vacio.\n";
                        } else {
                            maxH.pop(maxH.top());
                            std::cout << "Tope eliminado.\n";
                        }
                        break;
                    case false:
                        if (minH.empty()) {
                            std::cout << "El heap esta vacio.\n";
                        } else {
                            minH.pop(minH.top());
                            std::cout << "Tope eliminado.\n";
                        }
                        break;
                }
                break;

            case 3: // Consultar el tope
                switch (useMax) {
                    case true:
                        if (maxH.empty()) std::cout << "El heap esta vacio.\n";
                        else std::cout << "Tope: " << maxH.top() << "\n";
                        break;
                    case false:
                        if (minH.empty()) std::cout << "El heap esta vacio.\n";
                        else std::cout << "Tope: " << minH.top() << "\n";
                        break;
                }
                break;

            case 4: // Verificar si esta vacio
                switch (useMax) {
                    case true:  std::cout << (maxH.empty() ? "Si, esta vacio.\n" : "No, tiene elementos.\n"); break;
                    case false: std::cout << (minH.empty() ? "Si, esta vacio.\n" : "No, tiene elementos.\n"); break;
                }
                break;

            case 5: // Obtener el tamano
                switch (useMax) {
                    case true:  std::cout << "Tamano: " << maxH.size() << "\n"; break;
                    case false: std::cout << "Tamano: " << minH.size() << "\n"; break;
                }
                break;

            case 6: // HeapSort
                std::cout << "Cuantos valores tiene la lista? ";
                if (!(std::cin >> n)) {
                    if (std::cin.eof()) return 0;
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "Entrada invalida.\n";
                    break;
                }
                values.clear();
                i = 0;
                while (i < n) {
                    std::cout << "Valor " << (i + 1) << ": ";
                    if (std::cin >> value) {
                        values.push_back(value);
                        ++i;
                    } else {
                        if (std::cin.eof()) return 0;
                        std::cin.clear();
                        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                        std::cout << "Entrada invalida.\n";
                    }
                }

                // Ascendente: extraer del MinHeap
                minH.buildHeap(values);
                std::cout << "Ascendente: ";
                while (!minH.empty()) {
                    value = minH.top();
                    std::cout << value << " ";
                    minH.pop(value);
                }
                std::cout << "\n";

                // Descendente: extraer del MaxHeap
                maxH.buildHeap(values);
                std::cout << "Descendente: ";
                while (!maxH.empty()) {
                    value = maxH.top();
                    std::cout << value << " ";
                    maxH.pop(value);
                }
                std::cout << "\n";
                break;

            case 7: // Salir
                std::cout << "Adios.\n";
                return 0;

            default:
                std::cout << "Opcion invalida.\n";
        }
    }
}
