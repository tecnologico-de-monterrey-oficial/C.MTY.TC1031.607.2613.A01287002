#include "heap.h"

int main() {
    Heap<int> heap;

    heap.push(10);
    heap.push(20);
    heap.push(5);
    heap.push(15);

    std::cout << "Elementos del heap: ";
    for (const auto& elem : heap.data) {
        std::cout << elem << " ";
    }
    std::cout << std::endl;

    heap.pop(20);

    std::cout << "Elementos del heap después de borrar el 20: ";
    for (const auto& elem : heap.data) {
        std::cout << elem << " ";
    }
    std::cout << std::endl;

    return 0;
}