#include "graph-A.h"
#include "graph.h"
#include <iostream>

int main() {
    // ===== Lista de adyacencia (graph.h) =====
    std::cout << "=== Lista de adyacencia (Graph) ===\n";
    Graph graph;
    graph.addVertex("A");
    graph.addVertex("B");
    graph.addVertex("C");

    graph.addEdge(Edge("A", "B", 5));
    graph.addEdge(Edge("B", "C", 3));
    graph.print();

    std::cout << "BFS desde A: ";
    graph.BFS("A");
    std::cout << "\n\n";

    graph.addEdge(Edge("A", "C", 2));
    graph.print();

    // ===== Matriz de adyacencia (graph-A.h) =====
    std::cout << "\n=== Matriz de adyacencia (GraphAdjacent) ===\n";
    GraphAdjacent matrix;
    matrix.addVertex("A");
    matrix.addVertex("B");
    matrix.addVertex("C");
    matrix.addVertex("D");

    matrix.addEdge("A", "B", 4);
    matrix.addEdge("A", "C", 2);
    matrix.addEdge("C", "B", 1);
    matrix.addEdge("B", "D", 5);
    matrix.addEdge("C", "D", 8);
    matrix.printGraph();

    std::cout << "\nDFS desde A: ";
    matrix.DFS("A");

    // Dijkstra: el camino más corto de A a D es A -> C -> B -> D (2 + 1 + 5 = 8)
    std::cout << "Dijkstra A -> D:\n";
    int distancia = matrix.Dijkstra("A", "D");
    std::cout << "Distancia: " << distancia << "\n";

    // Sin la arista C -> B, el camino más corto cambia a A -> B -> D (4 + 5 = 9)
    matrix.removeEdge("C", "B");
    std::cout << "\nSin arista C -> B, Dijkstra A -> D:\n";
    distancia = matrix.Dijkstra("A", "D");
    std::cout << "Distancia: " << distancia << "\n";

    // Quitar B: queda el camino A -> C -> D (2 + 8 = 10)
    matrix.removeVertex("B");
    std::cout << "\nSin el vértice B:\n";
    matrix.printGraph();
    std::cout << "DFS desde A: ";
    matrix.DFS("A");
    std::cout << "Dijkstra A -> D:\n";
    distancia = matrix.Dijkstra("A", "D");
    std::cout << "Distancia: " << distancia << "\n";

    return 0;
}
