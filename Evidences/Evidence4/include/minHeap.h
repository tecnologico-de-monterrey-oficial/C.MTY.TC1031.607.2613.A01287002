#pragma once
#include <memory>
#include <iostream>
#include <vector>
#include <stdexcept>

template <typename T>
struct MinHeap {
    std::vector<T> data;

    int parent(int index) {
        return (index - 1) / 2;
    }

    int child(int index, bool left) {
        return left ? 2 * index + 1 : 2 * index + 2;
    }

    void heapifyUp(int index) {
        // Mientras que i > 0, entonces el padre de i es menor que i.
        // Aqui swappeamos padre e hijo
        while (index > 0 && data[index] < data[parent(index)]) {
            std::swap(data[index], data[parent(index)]);
            // Actualizamos el index al padre
            index = parent(index);
        }
    }

    void heapifyDown(int index) {
        int leftChild = child(index, true);
        int rightChild = child(index, false);
        int smallest = index;

        if (leftChild < data.size() && data[leftChild] < data[smallest]) {
            smallest = leftChild;
        }
        if (rightChild < data.size() && data[rightChild] < data[smallest]) {
            smallest = rightChild;
        }
        if (smallest != index) {
            std::swap(data[index], data[smallest]);
            heapifyDown(smallest);
        }
    }

    void push(const T& value) {
        // Insertamos usando pushback
        data.push_back(value);
        // Actualizamos la posición del elemento
        heapifyUp(data.size() - 1);
    }

    void pop(const T& value) {
        // Buscamos el valor en el heap
        int index = -1;
        for (int i = 0; i < data.size(); ++i) {
            if (data[i] == value) {
                index = i;
                break;
            }
        }

        // Si no encontramos el valor, retornamos
        if (index == -1) {
            return;
        }

        // Reemplazamos el valor a eliminar con el último elemento
        data[index] = data.back();
        data.pop_back();

        // Reajustamos el heap
        heapifyDown(index);
    }

    void buildHeap(const std::vector<T>& values) {
        data = values;
        for (int i = parent(data.size() - 1); i >= 0; --i) {
            heapifyDown(i);
        }
    }

    T top() const {
        if (data.empty()) {
            throw std::runtime_error("Heap is empty");
        }
        return data.front();
    }

    bool empty() const {
        return data.empty();
    }

    size_t size() const {
        return data.size();
    }
};
