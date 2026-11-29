#include "binaryHeap.h"

int main() {
    BinaryHeap<int> heap;

    heap.push(5);
    heap.push(25);
    heap.push(21);
    heap.push(10);
    heap.push(20);
    heap.push(15);
    heap.push(30);


    std::cout << "Elementos del heap: ";
    heap.print();

    std::cout << "Elemento inicial: " << heap.top() << std::endl;
    std::cout << "Tamaño del heap: " << heap.size() << std::endl;
    std::cout << "Profundidad del heap: " << heap.height() << std::endl;

    heap.pop();
    std::cout << "Después de pop, elemento inicial: " << heap.top() << std::endl;

    heap.printTree();

    std::cout << std::endl << std::endl;

    heap.sort();
    heap.print();
    heap.printTree();

    heap.print();

    return 0;
}