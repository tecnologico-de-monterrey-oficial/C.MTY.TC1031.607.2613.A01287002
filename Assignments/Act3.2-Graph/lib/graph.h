#pragma once

#include <string>
#include <iostream>
#include <vector>
#include <queue>

// Una arista dirigida: va de `source` a `target` y tiene un peso.
struct Edge {
    std::string source;
    std::string target;
    int weight = 0;

    Edge() = default;
    Edge(const std::string& src, const std::string& tgt, int w)
        : source(src), target(tgt), weight(w) {}
};

// Grafo dirigido y ponderado guardado en una lista de adyacencia.
// adjacencyList[i] contiene las aristas que salen del vértice vertices[i].
class Graph {
public:
    Graph() = default;
    int getVertexIndex(const std::string& vertex) const;
    void addEdge(const Edge& edge);
    void addVertex(const std::string& vertex);
    void print() const;
    void BFS(const std::string& startVertex) const;

private:
    std::vector<std::string> vertices;
    std::vector<std::vector<Edge>> adjacencyList;
};

// Devuelve la posición del vértice, o -1 si no existe.
int Graph::getVertexIndex(const std::string& vertex) const {
    for (size_t i = 0; i < vertices.size(); ++i) {
        if (vertices[i] == vertex) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

// Agrega un vértice nuevo. Si ya existe, muestra un error.
void Graph::addVertex(const std::string& vertex) {
    if (getVertexIndex(vertex) != -1) {
        std::cerr << "El vértice ya existe." << std::endl;
        return;
    }
    vertices.push_back(vertex);
    adjacencyList.push_back({});
}

// Agrega la arista a la lista de salida de su vértice origen.
// Ambos vértices deben existir.
void Graph::addEdge(const Edge& edge) {
    int srcIndex = getVertexIndex(edge.source);
    int tgtIndex = getVertexIndex(edge.target);

    if (srcIndex == -1 || tgtIndex == -1) {
        std::cerr << "No se ha encontrado uno o ambos vértices." << std::endl;
        return;
    }
    adjacencyList[srcIndex].push_back(edge);
}

// Imprime cada vértice seguido de sus aristas salientes: A -> (B, 3) (C, 1)
void Graph::print() const {
    for (size_t i = 0; i < vertices.size(); ++i) {
        std::cout << vertices[i] << " -> ";
        for (const Edge& edge : adjacencyList[i]) {
            std::cout << "(" << edge.target << ", " << edge.weight << ") ";
        }
        std::cout << std::endl;
    }
}

// Recorrido en anchura desde `startVertex`. Imprime los vértices en orden de visita.
void Graph::BFS(const std::string& startVertex) const {
    int startIndex = getVertexIndex(startVertex);
    if (startIndex == -1) {
        std::cerr << "El vértice inicial no existe." << std::endl;
        return;
    }

    std::vector<bool> visited(vertices.size(), false);
    std::queue<int> pending;  // vértices descubiertos que aún falta visitar

    visited[startIndex] = true;
    pending.push(startIndex);

    while (!pending.empty()) {
        int current = pending.front();
        pending.pop();
        std::cout << vertices[current] << " ";

        // Agregar a la cola los vecinos que todavía no se visitaron
        for (const Edge& edge : adjacencyList[current]) {
            int neighbor = getVertexIndex(edge.target);
            if (neighbor != -1 && !visited[neighbor]) {
                visited[neighbor] = true;
                pending.push(neighbor);
            }
        }
    }
}
