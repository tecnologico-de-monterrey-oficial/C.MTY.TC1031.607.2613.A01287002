#pragma once
#include <memory>
#include <iostream>    
#include <vector>
#include <stdexcept>
#include <cmath>

template <typename T>
struct BinaryHeap {
    std::vector<T> datos;
    bool minHeap;             // false: MaxHeap, true: MinHeap
    size_t comparisons = 0;   // comparaciones entre elementos

    BinaryHeap(bool minHeap = false) : minHeap(minHeap) {}

    void push(T val) {
        datos.push_back(std::move(val));
        siftUp(datos.size() - 1);
    }

    void pop() {
        if (datos.empty()) throw std::out_of_range("");
        datos[0] = std::move(datos.back());
        datos.pop_back();
        if (!datos.empty()) siftDown(0);
    }
    
    void print() const {
        for (const auto& val : datos) {
            std::cout << val << " ";
        }
        std::cout << std::endl;
    }

    void printTree(size_t index = 0, int depth = 0) const {
        if (index >= datos.size()) return;

        printTree(2 * index + 2, depth + 1); // Right child
        std::cout << std::string(depth * 4, ' ') << datos[index] << std::endl; // Current node
        printTree(2 * index + 1, depth + 1); // Left child
    }

    void sort() {
        std::vector<T> sorted;
        while (!datos.empty()) {
            sorted.push_back(top());
            pop();
        }
        datos = std::move(sorted);
    }

    const T& top() const {
        if (datos.empty()) throw std::out_of_range("Heap is empty");
        return datos[0];
    }

    const size_t size() const {
        return datos.size();
    }

    const bool isEmpty() const {
        return datos.empty();
    }

    const size_t height() const {
        if (datos.empty()) return 0;
        return static_cast<size_t>(std::floor(std::log2(datos.size()))) + 1;
    }

private:
    // true si a debe quedar arriba de b
    bool before(const T& a, const T& b) {
        comparisons++;
        return minHeap ? b > a : a > b;
    }

    void siftUp(size_t i) {
        auto indicePadre = [](size_t i) constexpr noexcept { return (i - 1) / 2; };

        while (i > 0) {
            size_t parent = indicePadre(i);
            if (before(datos[i], datos[parent])) {
                std::swap(datos[i], datos[parent]);
                i = parent;
            } else {
                break;
            }
        }
    }

    void siftDown(size_t i) {
        auto hijoIzquierdo = [](size_t i) constexpr noexcept { return 2 * i + 1; };
        auto hijoDerecho = [](size_t i) constexpr noexcept { return 2 * i + 2; };

        size_t size = datos.size();
        bool cambio;
        do {
            size_t hijoIzq = hijoIzquierdo(i);
            size_t hijoDer = hijoDerecho(i);
            size_t largest = i;

            if (hijoIzq < size && before(datos[hijoIzq], datos[largest])) {
                largest = hijoIzq;
            }
            if (hijoDer < size && before(datos[hijoDer], datos[largest])) {
                largest = hijoDer;
            }

            cambio = largest != i;  // para detener el bucle si no hay cambios
            if (cambio) {
                std::swap(datos[i], datos[largest]);
                i = largest;
            }
        } while (cambio);
    }
};

// Heap Sort usando BinaryHeap (max-heap): se saca el mayor y se coloca al final -> orden ascendente
template <typename T>
void heapSort(std::vector<T>& v) {
    BinaryHeap<T> heap;
    for (auto& x : v) heap.push(std::move(x));
    for (size_t i = v.size(); i-- > 0;) {
        v[i] = heap.top();
        heap.pop();
    }
}