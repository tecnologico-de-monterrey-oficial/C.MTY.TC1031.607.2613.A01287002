#pragma once
#include <string>
#include <iostream>
#include <queue>

// Grafo dirigido y ponderado guardado en una matriz de adyacencia.
// matrix[i][j] = peso de la arista del vértice i al vértice j.
// El valor 0 significa "no hay arista".
class GraphAdjacent {
private:
    static const int MAX_VERTICES = 8;

    int matrix[MAX_VERTICES][MAX_VERTICES] = {};
    std::string vertices[MAX_VERTICES];
    int size = 0;  // cantidad de vértices que hay actualmente

    void dfsVisit(int index, bool visited[]);

public:
    GraphAdjacent() = default;
    void addVertex(std::string vertex);
    void removeVertex(std::string vertex);
    void addEdge(std::string from, std::string to, int weight = 1);
    void removeEdge(std::string from, std::string to);
    void printGraph();
    void BFS(std::string startVertex);
    void DFS(std::string startVertex);
    int Dijkstra(std::string from, std::string to);
    int findVertexIndex(std::string vertex);
};

// Devuelve la posición del vértice en el arreglo, o -1 si no existe.
int GraphAdjacent::findVertexIndex(std::string vertex) {
    for (int i = 0; i < size; ++i) {
        if (vertices[i] == vertex) {
            return i;
        }
    }
    return -1;
}

// Agrega un vértice al final. Si ya hay 8, no hace nada.
void GraphAdjacent::addVertex(std::string vertex) {
    if (size < MAX_VERTICES) {
        vertices[size] = vertex;
        size++;
    }
}

// Agrega una arista de `from` a `to` con el peso dado (por defecto 1).
void GraphAdjacent::addEdge(std::string from, std::string to, int weight) {
    if (weight <= 0) {
        std::cerr << "El peso debe ser mayor que 0 (0 significa sin arista)." << std::endl;
        return;
    }
    int f = findVertexIndex(from);
    int t = findVertexIndex(to);
    if (f != -1 && t != -1) {
        matrix[f][t] = weight;
    }
}

// Elimina un vértice junto con todas sus aristas (entrantes y salientes).
// Los vértices que estaban después se recorren una posición hacia atrás.
void GraphAdjacent::removeVertex(std::string vertex) {
    int idx = findVertexIndex(vertex);
    if (idx == -1) {
        std::cerr << "El vértice no existe." << std::endl;
        return;
    }

    // 1. Quitar el nombre del vértice de la lista
    for (int i = idx; i < size - 1; ++i) {
        vertices[i] = vertices[i + 1];
    }

    // 2. Quitar su columna (aristas que llegaban a él)
    for (int i = 0; i < size; ++i) {
        for (int j = idx; j < size - 1; ++j) {
            matrix[i][j] = matrix[i][j + 1];
        }
    }

    // 3. Quitar su fila (aristas que salían de él)
    for (int i = idx; i < size - 1; ++i) {
        for (int j = 0; j < size; ++j) {
            matrix[i][j] = matrix[i + 1][j];
        }
    }

    size--;

    // Limpiar la última fila y columna libres, porque addVertex no las reinicia
    for (int i = 0; i <= size; ++i) {
        matrix[i][size] = 0;
        matrix[size][i] = 0;
    }
    vertices[size] = "";
}

// Elimina la arista de `from` a `to`. No borra los vértices.
void GraphAdjacent::removeEdge(std::string from, std::string to) {
    int f = findVertexIndex(from);
    int t = findVertexIndex(to);
    if (f == -1 || t == -1) {
        std::cerr << "No se ha encontrado uno o ambos vértices." << std::endl;
        return;
    }
    matrix[f][t] = 0;
}

// Recorrido en anchura desde `startVertex`. Imprime los vértices en orden de visita.
void GraphAdjacent::BFS(std::string startVertex) {
    int start = findVertexIndex(startVertex);
    if (start == -1) {
        std::cerr << "El vértice inicial no existe." << std::endl;
        return;
    }

    bool visited[MAX_VERTICES] = {};
    std::queue<int> pending;  // vértices descubiertos que aún falta visitar
    visited[start] = true;
    pending.push(start);

    while (!pending.empty()) {
        int current = pending.front();
        pending.pop();
        std::cout << vertices[current] << " ";

        // Agregar a la cola los vecinos que todavía no se visitaron
        for (int next = 0; next < size; ++next) {
            if (matrix[current][next] > 0 && !visited[next]) {
                visited[next] = true;
                pending.push(next);
            }
        }
    }
    std::cout << std::endl;
}

// Visita el vértice `index` y, de forma recursiva, sus vecinos que aún no se visitaron.
void GraphAdjacent::dfsVisit(int index, bool visited[]) {
    visited[index] = true;
    std::cout << vertices[index] << " ";
    for (int next = 0; next < size; ++next) {
        if (matrix[index][next] > 0 && !visited[next]) {
            dfsVisit(next, visited);
        }
    }
}

// Recorrido en profundidad desde `startVertex`. Imprime los vértices en orden de visita.
void GraphAdjacent::DFS(std::string startVertex) {
    int start = findVertexIndex(startVertex);
    if (start == -1) {
        std::cerr << "El vértice inicial no existe." << std::endl;
        return;
    }
    bool visited[MAX_VERTICES] = {};
    dfsVisit(start, visited);
    std::cout << std::endl;
}

// Camino más corto de `from` a `to` (algoritmo de Dijkstra).
// Imprime el camino y devuelve la distancia total, o -1 si no hay camino.
// Versión sencilla de O(V^2): suficiente para 8 vértices.
int GraphAdjacent::Dijkstra(std::string from, std::string to) {
    int src = findVertexIndex(from);
    int dst = findVertexIndex(to);
    if (src == -1 || dst == -1) {
        std::cerr << "No se ha encontrado uno o ambos vértices." << std::endl;
        return -1;
    }

    const int INF = 1000000000;     // "infinito": distancia todavía desconocida
    int dist[MAX_VERTICES];         // distancia mínima conocida desde src
    int prev[MAX_VERTICES];         // vértice anterior en el camino (para reconstruirlo)
    bool done[MAX_VERTICES] = {};   // la distancia de este vértice ya es definitiva

    for (int i = 0; i < size; ++i) {
        dist[i] = INF;
        prev[i] = -1;
    }
    dist[src] = 0;

    for (int count = 0; count < size; ++count) {
        // Elegir el vértice no terminado con la menor distancia
        int u = -1;
        for (int i = 0; i < size; ++i) {
            if (!done[i] && dist[i] < INF && (u == -1 || dist[i] < dist[u])) {
                u = i;
            }
        }
        if (u == -1) {
            break;  // los vértices que faltan no se pueden alcanzar
        }
        done[u] = true;

        // Revisar si pasar por u mejora la distancia a cada vecino
        for (int v = 0; v < size; ++v) {
            if (matrix[u][v] > 0 && dist[u] + matrix[u][v] < dist[v]) {
                dist[v] = dist[u] + matrix[u][v];
                prev[v] = u;
            }
        }
    }

    if (dist[dst] == INF) {
        std::cout << "No hay camino de " << from << " a " << to << std::endl;
        return -1;
    }

    // Reconstruir el camino de destino a origen, luego imprimirlo al revés
    int path[MAX_VERTICES];
    int length = 0;
    for (int v = dst; v != -1; v = prev[v]) {
        path[length++] = v;
    }
    for (int i = length - 1; i >= 0; --i) {
        std::cout << vertices[path[i]];
        if (i > 0) {
            std::cout << " -> ";
        }
    }
    std::cout << std::endl;
    return dist[dst];
}

// Imprime la matriz de adyacencia.
void GraphAdjacent::printGraph() {
    std::cout << "Graph adjacency matrix:\n";
    for (int i = 0; i < size; ++i) {
        for (int j = 0; j < size; ++j) {
            std::cout << matrix[i][j] << " ";
        }
        std::cout << "\n";
    }
}
