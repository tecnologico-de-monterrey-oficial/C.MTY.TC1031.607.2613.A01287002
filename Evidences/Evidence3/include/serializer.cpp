#include "serializer.h"
#include <chrono>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <format>
#include <stdexcept>

static const char* MONTHS[12] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun",
                                 "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};

// Regresa el valor crudo de "key": ... (sin comillas si es string)
static std::string field(const std::string& line, const std::string& key) {
    size_t pos = line.find("\"" + key + "\"");
    if (pos == std::string::npos) throw std::runtime_error("Missing key '" + key + "' in: " + line);
    pos = line.find(':', pos) + 1;
    while (line[pos] == ' ') pos++;

    if (line[pos] == '"') {
        size_t end = line.find('"', pos + 1);
        return line.substr(pos + 1, end - pos - 1);
    }
    size_t end = line.find_first_of(",}", pos);
    return line.substr(pos, end - pos);
}

uint32_t JSONParser::parseIP(const std::string& ip) {
    unsigned a, b, c, d;
    if (sscanf(ip.c_str(), "%u.%u.%u.%u", &a, &b, &c, &d) != 4 || a > 255 || b > 255 || c > 255 || d > 255)
        throw std::runtime_error("Invalid IP: " + ip);
    return ipToInt({(uint_least8_t)a, (uint_least8_t)b, (uint_least8_t)c, (uint_least8_t)d});
}

LogEntry JSONParser::parseLine(const std::string& line) {
    DayTime dt = {};
    std::string month = field(line, "month");
    for (int i = 0; i < 12; i++) if (month == MONTHS[i]) dt.month = i + 1;
    if (month == "Set") dt.month = 9;  // el log trae "Set" (septiembre en español)
    if (dt.month == 0) throw std::runtime_error("Invalid month: " + month);

    int day = std::stoi(field(line, "day"));
    int year = std::stoi(field(line, "year"));
    // rechaza dias que no existen en ese mes y año (30 de febrero, 31 de abril)
    if (day < 1 || day > 31 ||
        !std::chrono::year_month_day{std::chrono::year{year}, std::chrono::month{(unsigned)dt.month},
                                     std::chrono::day{(unsigned)day}}.ok())
        throw std::runtime_error("Invalid day: " + std::to_string(day));
    dt.day = day;
    dt.year = year;

    int h, m, s;
    std::string time = field(line, "time");
    if (sscanf(time.c_str(), "%d:%d:%d", &h, &m, &s) != 3 || h < 0 || h > 23 || m < 0 || m > 59 || s < 0 || s > 59)
        throw std::runtime_error("Invalid time: " + time);
    dt.hour = h;
    dt.minute = m;
    dt.second = s;

    std::string message = field(line, "message");
    if (message.find_first_not_of(" \t") == std::string::npos) throw std::runtime_error("Empty message in: " + line);

    return {parseIP(field(line, "ip")), daytimeToU64(&dt), message};
}

std::vector<LogEntry> JSONParser::readFile(const std::string& filename) {
    std::ifstream in(filename);
    if (!in) throw std::runtime_error("Could not open file: " + filename);

    std::vector<LogEntry> entries;
    std::string line;
    size_t lineNo = 0;
    while (std::getline(in, line)) {
        lineNo++;
        if (line.find('{') == std::string::npos) continue;  // salta "[" y "]"
        try {
            entries.push_back(parseLine(line));
        } catch (const std::exception& e) {
            // el log trae registros corruptos a propósito: se reportan y se ignoran
            std::cerr << "Linea " << lineNo << " ignorada: " << e.what() << "\n";
        }
    }
    return entries;
}

std::string JSONParser::ipToString(uint32_t ip) {
    IPAddress a = u32TpIP(ip);
    return std::format("{}.{}.{}.{}", +a.a, +a.b, +a.c, +a.d);
}

std::string JSONParser::dayTimeToString(uint64_t daytime) {
    DayTime dt = u64ToDayTime(daytime);
    return printDayTime(dt);
}

std::string JSONSerializer::serialize(const LogEntry& e) {
    DayTime dt = u64ToDayTime(e.daytime);
    return std::format(R"({{"month": "{}", "day": {}, "year": {}, "time": "{:02}:{:02}:{:02}", "ip": "{}", "message": "{}"}})",
                       MONTHS[dt.month - 1], +dt.day, +dt.year, +dt.hour, +dt.minute, +dt.second,
                       JSONParser::ipToString(e.ip), e.message);
}

void JSONSerializer::writeFile(const std::string& filename, const std::vector<LogEntry>& entries) {
    std::ofstream out(filename);
    if (!out) throw std::runtime_error("Could not open file for writing: " + filename);

    out << "[\n";
    for (size_t i = 0; i < entries.size(); i++)
        out << "  " << serialize(entries[i]) << (i + 1 < entries.size() ? ",\n" : "\n");
    out << "]\n";
}
