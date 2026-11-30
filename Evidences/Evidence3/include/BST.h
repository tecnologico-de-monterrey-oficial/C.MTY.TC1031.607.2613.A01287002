#pragma once
#include <memory>
#include <cstdint>
#include <algorithm>
#include <utility>
#include <vector>

struct BSTNode {
    uint32_t ip;
    size_t count = 1;
    std::unique_ptr<BSTNode> left;
    std::unique_ptr<BSTNode> right;

    BSTNode(uint32_t ip) : ip(ip) {}
};

class BST {
    std::unique_ptr<BSTNode> root;
    size_t nodes = 0;

    static size_t height(const BSTNode* n) {
        return n ? 1 + std::max(height(n->left.get()), height(n->right.get())) : 0;
    }

    static void inorder(const BSTNode* n, std::vector<std::pair<uint32_t, size_t>>& out) {
        if (!n) return;
        inorder(n->left.get(), out);
        out.push_back({n->ip, n->count});
        inorder(n->right.get(), out);
    }

    template <typename F>
    static void inorder(const BSTNode* n, F& visit) {
        if (!n) return;
        inorder(n->left.get(), visit);
        visit(n->ip, n->count);
        inorder(n->right.get(), visit);
    }

public:
    struct SearchResult {
        size_t count;        // 0 si no existe
        size_t comparisons;  // nodos visitados
    };

    void insert(uint32_t ip) {
        if (!root) {
            root = std::make_unique<BSTNode>(ip);
            nodes++;
            return;
        }

        BSTNode* cur = root.get();
        while (true) {
            if (ip == cur->ip) {
                cur->count++;
                return;
            }

            auto& next = (ip < cur->ip) ? cur->left : cur->right;
            if (!next) {
                next = std::make_unique<BSTNode>(ip);
                nodes++;
                return;
            }
            cur = next.get();
        }
    }

    SearchResult search(uint32_t ip) const {
        size_t comparisons = 0;
        const BSTNode* cur = root.get();

        while (cur) {
            comparisons++;
            if (ip == cur->ip) {
                return {cur->count, comparisons};
            }
            cur = (ip < cur->ip) ? cur->left.get() : cur->right.get();
        }

        return {0, comparisons};
    }

    size_t size() const { return nodes; }

    // shortcut: recursivo, profundidad = altura; si insertas IPs ya ordenadas el árbol degenera a lista
    size_t height() const { return height(root.get()); }

    // visit(ip, count) en orden ascendente de IP (usado por partB1)
    template <typename F>
    void inorder(F visit) const { inorder(root.get(), visit); }

    // pares (ip, apariciones) en orden ascendente de IP
    std::vector<std::pair<uint32_t, size_t>> inorder() const {
        std::vector<std::pair<uint32_t, size_t>> out;
        inorder(root.get(), out);
        return out;
    }
};
