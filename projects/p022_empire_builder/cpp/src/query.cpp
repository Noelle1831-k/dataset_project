#include "app.hpp"

std::vector<std::string> query_buildings(const Empire &emp) {
    std::vector<std::string> rows;
    for (int i = 0; i < BUILDING_COUNT; ++i) {
        if (emp.buildings[i] > 0) {
            rows.push_back("B " + std::string(BUILDING_ORDER[i]) + " "
                           + std::to_string(emp.buildings[i]));
        }
    }
    if (rows.empty()) {
        rows.push_back("B NONE 0");
    }
    return rows;
}

std::vector<std::string> query_units(const Empire &emp) {
    std::vector<std::string> rows;
    for (int i = 0; i < UNIT_COUNT; ++i) {
        if (emp.units[i] > 0) {
            rows.push_back("U " + std::string(UNIT_ORDER[i]) + " "
                           + std::to_string(emp.units[i]));
        }
    }
    if (rows.empty()) {
        rows.push_back("U NONE 0");
    }
    return rows;
}

std::vector<std::string> query_resources(const Empire &emp, int depth) {
    std::vector<std::string> rows;
    std::string line = "RES " + std::to_string(emp.gold);
    line += " " + std::to_string(emp.food);
    line += " " + std::to_string(emp.wood);
    line += " " + std::to_string(emp.turn);
    line += " " + std::to_string(depth);
    rows.push_back(line);
    return rows;
}

std::vector<std::string> query_top(const Empire &emp, long long k) {
    std::vector<Row> ranked = top_k(emp, k);
    std::vector<std::string> lines;
    long long rank = 1;
    for (size_t i = 0; i < ranked.size(); ++i) {
        std::string line = "T " + std::to_string(rank);
        line += " " + ranked[i].key;
        line += " " + std::to_string(ranked[i].count);
        lines.push_back(line);
        rank += 1;
    }
    if (lines.empty()) {
        lines.push_back("T NONE 0");
    }
    return lines;
}

std::vector<std::string> query_range(const Empire &emp, long long low,
                                     long long high) {
    std::vector<std::string> lines;
    for (int i = 0; i < BUILDING_COUNT; ++i) {
        long long count = emp.buildings[i];
        if (count >= low && count <= high) {
            lines.push_back("R " + std::string(BUILDING_ORDER[i]) + " "
                            + std::to_string(count));
        }
    }
    if (lines.empty()) {
        lines.push_back("R NONE 0");
    }
    return lines;
}
