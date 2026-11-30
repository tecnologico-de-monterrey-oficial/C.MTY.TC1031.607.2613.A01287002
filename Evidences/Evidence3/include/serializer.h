#pragma once
#include <string>
#include <vector>
#include <cstdint>
#include "hashFunctions.h"

//   {"month": "Nov", "day": 13, "year": 2024, "time": "00:55:47", "ip": "10.14.88.9", "message": "Privilege Escalation Attempt"},

// IP y fecha guardadas en su forma numérica (como en Evidencia 1 y 2) para compararlas directamente
struct LogEntry {
    uint32_t ip;        // ipToInt
    uint64_t daytime;   // daytimeToU64
    std::string message;

    // Orden: IP, luego fecha
    bool operator>(const LogEntry& o) const {
        return ip != o.ip ? ip > o.ip : daytime > o.daytime;
    }
};

inline constexpr const char* MONTHS[12] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun",
                                           "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};

class JSONParser {
public:
    static LogEntry parseLine(const std::string& line);
    static std::vector<LogEntry> readFile(const std::string& filename);

    static uint32_t parseIP(const std::string& ip);
    static std::string ipToString(uint32_t ip);
    static std::string dayTimeToString(uint64_t daytime);
};

class JSONSerializer {
public:
    static std::string serialize(const std::string& key, const std::string& value) {
        return "{\"" + key + "\": \"" + value + "\"}";
    }

    static std::string serialize(const std::string& key, int value) {
        return "{\"" + key + "\": " + std::to_string(value) + "}";
    }

    static std::string serialize(const std::string& key, double value) {
        return "{\"" + key + "\": " + std::to_string(value) + "}";
    }

    // Mismo formato que una línea del archivo de entrada
    static std::string serialize(const LogEntry& entry);
    static void writeFile(const std::string& filename, const std::vector<LogEntry>& entries);
};
