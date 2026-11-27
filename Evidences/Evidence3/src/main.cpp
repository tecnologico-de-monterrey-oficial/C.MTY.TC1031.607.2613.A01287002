#include "binaryHeap.h"

int main() {
    BinaryHeap<int> heap;
    heap.push(10);
    heap.push(20);
    heap.push(5);
    heap.push(15);

    std::cout << "Elementos del heap: ";
    heap.print();

    std::cout << "Elemento inicial: " << heap.top() << std::endl;
    std::cout << "Tamaño del heap: " << heap.size() << std::endl;
    std::cout << "Profundidad del heap: " << heap.height() << std::endl;

    heap.pop();
    std::cout << "Después de pop, elemento inicial: " << heap.top() << std::endl;

    heap.printTree();

    return 0;
}