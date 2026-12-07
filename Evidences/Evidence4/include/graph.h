#pragma once
#include <iostream>
#include <queue>
#include <string>
#include <vector>
#include "hashTable.h"
#include "minHeap.h"

enum Medio { TREN = 0, CARRO = 1, AMBOS = 2 };  // AMBOS: solo para recorridos (BFS/DFS)
enum Metrica { KM = 0, MIN = 1 };

const int NO_EXISTE = -1;
const long long INF = 1LL << 60;

// Arista dirigida (Act 3.2) con los dos medios: tiempo en minutos y distancia en km
struct Arista {
    int destino;
    int minutos[2] = {NO_EXISTE, NO_EXISTE};
    int km[2] = {NO_EXISTE, NO_EXISTE};

    bool existe(Medio m) const {
        if (m == AMBOS) return existe(TREN) || existe(CARRO);
        return minutos[m] != NO_EXISTE;
    }
    int peso(Medio m, Metrica t) const { return t == KM ? km[m] : minutos[m]; }
};

// Elemento del heap: se compara solo por distancia (el heap es de mínimos)
struct Item {
    long long dist;
    int v;
    bool operator<(const Item& o) const { return dist < o.dist; }
    bool operator==(const Item& o) const { return dist == o.dist && v == o.v; }
};

struct ResultadoDijkstra {
    std::vector<long long> dist;  // INF si no se alcanza
    std::vector<int> prev;
    int push = 0, pop = 0, descartados = 0, relajaciones = 0;
};

class Graph {
public:
    std::vector<std::string> nombres;           // nombre original por vértice
    std::vector<std::vector<Arista>> adj;
    HashTable indice;                           // nombre normalizado -> vértice

    int getVertexIndex(const std::string& nombre) const { return indice.search(normalizar(nombre)).valor; }

    int addVertex(const std::string& nombre) {
        int i = getVertexIndex(nombre);
        if (i != -1) return i;
        i = nombres.size();
        indice.insert(normalizar(nombre), i);
        nombres.push_back(nombre);
        adj.push_back({});
        return i;
    }

    // Si ya hay arista u->v la completa (la fila del CSV trae ambos medios juntos)
    void addEdge(int u, int v, const Arista& a) {
        for (Arista& e : adj[u]) if (e.destino == v) { e = a; return; }
        adj[u].push_back(a);
        adj[u].back().destino = v;
    }

    // BFS con cola (Act 3.2): orden de visita. Si se pasa `nivel`, guarda la distancia
    // en aristas desde `inicio` (-1 = no alcanzado).
    std::vector<int> BFS(int inicio, Medio medio, std::vector<int>* nivel = nullptr) const {
        std::vector<int> orden;
        std::vector<bool> visto(nombres.size(), false);
        std::vector<int> niveles(nombres.size(), -1);
        std::queue<int> cola;
        visto[inicio] = true;
        niveles[inicio] = 0;
        cola.push(inicio);
        while (!cola.empty()) {
            int u = cola.front(); cola.pop();
            orden.push_back(u);
            for (const Arista& e : adj[u])
                if (e.existe(medio) && !visto[e.destino]) {
                    visto[e.destino] = true;
                    niveles[e.destino] = niveles[u] + 1;
                    cola.push(e.destino);
                }
        }
        if (nivel) *nivel = niveles;
        return orden;
    }

    // DFS recursivo (Act 3.2): orden de visita
    std::vector<int> DFS(int inicio, Medio medio) const {
        std::vector<int> orden;
        std::vector<bool> visto(nombres.size(), false);
        dfsVisit(inicio, medio, visto, orden);
        return orden;
    }

    // Dijkstra con MinHeap de Act 3.1 y eliminación perezosa: se insertan duplicados
    // y al sacar uno obsoleto (dist > dist[v]) se descarta.
    ResultadoDijkstra Dijkstra(int origen, Medio medio, Metrica metrica) const {
        ResultadoDijkstra r;
        r.dist.assign(nombres.size(), INF);
        r.prev.assign(nombres.size(), -1);
        MinHeap<Item> heap;
        r.dist[origen] = 0;
        heap.push({0, origen}); r.push++;
        while (!heap.empty()) {
            Item it = heap.top();
            heap.pop(it);       // el MinHeap de Act 3.1 saca por valor; top() está en el índice 0
            r.pop++;
            if (it.dist > r.dist[it.v]) { r.descartados++; continue; }
            for (const Arista& e : adj[it.v]) {
                if (!e.existe(medio)) continue;
                long long nd = it.dist + e.peso(medio, metrica);
                if (nd < r.dist[e.destino]) {
                    r.dist[e.destino] = nd;
                    r.prev[e.destino] = it.v;
                    r.relajaciones++;
                    heap.push({nd, e.destino}); r.push++;
                }
            }
        }
        return r;
    }

    // Reordena los vecinos de cada vértice según `porNombre` (vértices ya ordenados por nombre).
    // Sin ordenar de nuevo: se reparte cada arista, recorriendo los destinos en ese orden.
    void ordenarVecinos(const std::vector<int>& porNombre) {
        std::vector<std::vector<std::pair<int, Arista>>> entrantes(nombres.size());
        for (size_t u = 0; u < adj.size(); ++u)
            for (const Arista& e : adj[u]) entrantes[e.destino].push_back({(int)u, e});
        for (auto& vecinos : adj) vecinos.clear();
        for (int destino : porNombre)
            for (const auto& [u, e] : entrantes[destino]) adj[u].push_back(e);
    }

    // Arista u -> v, o nullptr si no existe.
    const Arista* findEdge(int u, int v) const {
        for (const Arista& e : adj[u]) if (e.destino == v) return &e;
        return nullptr;
    }

    // Vértices del camino origen -> destino (vacío si no hay ruta).
    std::vector<int> ruta(const ResultadoDijkstra& r, int destino) const {
        std::vector<int> camino;
        if (r.dist[destino] == INF) return camino;
        for (int v = destino; v != -1; v = r.prev[v]) camino.insert(camino.begin(), v);
        return camino;
    }

    std::string camino(const ResultadoDijkstra& r, int destino) const {
        if (r.dist[destino] == INF) return "";
        std::string s = nombres[destino];
        for (int v = r.prev[destino]; v != -1; v = r.prev[v]) s = nombres[v] + " -> " + s;
        return s;
    }

private:
    void dfsVisit(int u, Medio medio, std::vector<bool>& visto, std::vector<int>& orden) const {
        visto[u] = true;
        orden.push_back(u);
        for (const Arista& e : adj[u])
            if (e.existe(medio) && !visto[e.destino]) dfsVisit(e.destino, medio, visto, orden);
    }
};
