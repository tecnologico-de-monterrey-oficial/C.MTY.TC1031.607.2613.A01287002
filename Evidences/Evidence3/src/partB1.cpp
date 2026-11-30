#include "binaryHeap.h"
#include "BST.h"
#include "serializer.h"
#include <algorithm>
#include <cassert>
#include <filesystem>
#include <fstream>

int main() {
    std::vector<LogEntry> entries = JSONParser::readFile("data/log607-3.json");
    std::cout << "Registros leidos: " << entries.size() << "\n";

    // BST con el orden original del archivo (insertarlo ya ordenado lo degeneraría a lista)
    BST tree;
    for (const auto& e : entries) tree.insert(e.ip);

    // -- Heap Sort por IP y luego fecha --
    heapSort(entries);
    assert(std::is_sorted(entries.begin(), entries.end(),
                          [](const LogEntry& a, const LogEntry& b) { return b > a; }));

    std::filesystem::create_directories("out");
    JSONSerializer::writeFile("out/sorted607-3.json", entries);
    std::cout << "Ordenado con Heap Sort -> out/sorted607-3.json\n";

    // -- BST --
    std::cout << "BST size (IPs unicas): " << tree.size() << "\n";
    std::cout << "BST height: " << tree.height() << "\n";

    std::ofstream ipsOut("out/ips607-3.txt");
    size_t total = 0, prev = 0;
    bool first = true;
    tree.inorder([&](uint32_t ip, size_t count) {
        assert(first || ip > prev);
        first = false;
        prev = ip;
        total += count;
        ipsOut << JSONParser::ipToString(ip) << " " << count << "\n";
    });
    assert(total == entries.size());
    std::cout << "Recorrido inorden -> out/ips607-3.txt\n";

    std::string ip;
    std::cout << "\nIP a buscar (vacio para salir): ";
    while (std::getline(std::cin, ip) && !ip.empty()) {
        try {
            auto r = tree.search(JSONParser::parseIP(ip));
            std::cout << "  apariciones: " << r.count << ", comparaciones: " << r.comparisons << "\n";
        } catch (const std::exception& ex) {
            std::cout << "  " << ex.what() << "\n";
        }
        std::cout << "IP a buscar (vacio para salir): ";
    }
    return 0;
}
