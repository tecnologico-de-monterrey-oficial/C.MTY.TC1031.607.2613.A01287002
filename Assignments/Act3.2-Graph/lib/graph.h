#pragma once

#include <string>
#include <iostream>
#include <vector>
#include <queue>
#include <climits>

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
    void removeVertex(const std::string& vertex);
    void removeEdge(const std::string& source, const std::string& target);
    void print() const;
    void BFS(const std::string& startVertex) const;
    void DFS(const std::string& startVertex) const;
    int Dijkstra(const std::string& from, const std::string& to) const;

private:
    std::vector<std::string> vertices;
    std::vector<std::vector<Edge>> adjacencyList;

    void dfsVisit(int index, std::vector<bool>& visited) const;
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

// Elimina un vértice junto con todas sus aristas (entrantes y salientes).
void Graph::removeVertex(const std::string& vertex) {
    int index = getVertexIndex(vertex);
    if (index == -1) {
        std::cerr << "El vértice no existe." << std::endl;
        return;
    }
    // Quitar las aristas que llegaban a él.
    // Se recorre de atrás hacia adelante para que borrar no salte elementos.
    for (std::vector<Edge>& edges : adjacencyList) {
        for (int i = static_cast<int>(edges.size()) - 1; i >= 0; --i) {
            if (edges[i].target == vertex) {
                edges.erase(edges.begin() + i);
            }
        }
    }

    // Quitar el vértice y su lista de aristas salientes
    adjacencyList.erase(adjacencyList.begin() + index);
    vertices.erase(vertices.begin() + index);
}

// Elimina la arista de `source` a `target`. No borra los vértices.
void Graph::removeEdge(const std::string& source, const std::string& target) {
    int srcIndex = getVertexIndex(source);
    if (srcIndex == -1 || getVertexIndex(target) == -1) {
        std::cerr << "No se ha encontrado uno o ambos vértices." << std::endl;
        return;
    }
    std::vector<Edge>& edges = adjacencyList[srcIndex];
    for (int i = static_cast<int>(edges.size()) - 1; i >= 0; --i) {
        if (edges[i].target == target) {
            edges.erase(edges.begin() + i);
        }
    }
}

// Visita el vértice `index` y, de forma recursiva, sus vecinos que aún no se visitaron.
void Graph::dfsVisit(int index, std::vector<bool>& visited) const {
    visited[index] = true;
    std::cout << vertices[index] << " ";
    for (const Edge& edge : adjacencyList[index]) {
        int neighbor = getVertexIndex(edge.target);
        if (!visited[neighbor]) {
            dfsVisit(neighbor, visited);
        }
    }
}

// Recorrido en profundidad desde `startVertex`. Imprime los vértices en orden de visita.
void Graph::DFS(const std::string& startVertex) const {
    int startIndex = getVertexIndex(startVertex);
    if (startIndex == -1) {
        std::cerr << "El vértice inicial no existe." << std::endl;
        return;
    }
    std::vector<bool> visited(vertices.size(), false);
    dfsVisit(startIndex, visited);
    std::cout << std::endl;
}

// Camino más corto de `from` a `to` (algoritmo de Dijkstra).
// Imprime el camino y devuelve la distancia total, o -1 si no hay camino.
// No funciona con pesos negativos, así que en ese caso muestra un error.
int Graph::Dijkstra(const std::string& from, const std::string& to) const {
    int src = getVertexIndex(from);
    int dst = getVertexIndex(to);
    if (src == -1 || dst == -1) {
        std::cerr << "No se ha encontrado uno o ambos vértices." << std::endl;
        return -1;
    }
    for (const std::vector<Edge>& edges : adjacencyList) {
        for (const Edge& edge : edges) {
            if (edge.weight < 0) {
                std::cerr << "Dijkstra no admite pesos negativos." << std::endl;
                return -1;
            }
        }
    }

    int count = static_cast<int>(vertices.size());
    std::vector<int> dist(count, INT_MAX);   // INT_MAX = distancia todavía desconocida
    std::vector<int> prev(count, -1);        // vértice anterior en el camino
    std::vector<bool> done(count, false);    // la distancia de este vértice ya es definitiva
    dist[src] = 0;

    for (int step = 0; step < count; ++step) {
        // Elegir el vértice no terminado con la menor distancia
        int u = -1;
        for (int i = 0; i < count; ++i) {
            if (!done[i] && dist[i] != INT_MAX && (u == -1 || dist[i] < dist[u])) {
                u = i;
            }
        }
        if (u == -1) {
            break;  // los vértices que faltan no se pueden alcanzar
        }
        done[u] = true;

        // Revisar si pasar por u mejora la distancia a cada vecino
        for (const Edge& edge : adjacencyList[u]) {
            int v = getVertexIndex(edge.target);
            // Se resta en lugar de sumar para no desbordar el int
            if (edge.weight < dist[v] - dist[u]) {
                dist[v] = dist[u] + edge.weight;
                prev[v] = u;
            }
        }
    }

    if (dist[dst] == INT_MAX) {
        std::cout << "No hay camino de " << from << " a " << to << std::endl;
        return -1;
    }

    // Reconstruir el camino de destino a origen, insertando cada vértice al inicio
    std::string path = vertices[dst];
    for (int v = prev[dst]; v != -1; v = prev[v]) {
        path = vertices[v] + " -> " + path;
    }
    std::cout << path << std::endl;
    return dist[dst];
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
