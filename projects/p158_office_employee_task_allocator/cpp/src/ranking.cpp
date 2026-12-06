#include "app.hpp"

int employeeUtil(Store &st, const Employee &emp, int &loadOut, int &activeOut) {
    int load = empLoad(st, emp.id);
    int active = empActiveCount(st, emp.id);
    loadOut = load;
    activeOut = active;
    return utilBp(load, emp.cap);
}

std::vector<std::string> rankEmps(Store &st, int k) {
    struct Row {
        int util;
        int load;
        int active;
        int id;
        std::string name;
        int cap;
    };
    std::vector<Row> rows;
    std::vector<Employee *> emps = sortedEmps(st);
    for (std::size_t i = 0; i < emps.size(); i += 1) {
        Row row;
        row.id = emps[i]->id;
        row.name = emps[i]->name;
        row.cap = emps[i]->cap;
        row.util = employeeUtil(st, *emps[i], row.load, row.active);
        rows.push_back(row);
    }
    std::sort(rows.begin(), rows.end(), [](const Row &left, const Row &right) {
        if (left.util != right.util) {
            return left.util > right.util;
        }
        if (left.load != right.load) {
            return left.load > right.load;
        }
        return left.id < right.id;
    });
    std::vector<std::string> lines;
    lines.push_back("RANK " + std::to_string(k) + " of " + std::to_string((int)st.emps.size()));
    int place = 0;
    for (std::size_t i = 0; i < rows.size() && (int)i < k; i += 1) {
        place += 1;
        lines.push_back("R " + std::to_string(place) + " E" + std::to_string(rows[i].id) +
            " " + rows[i].name + " util=" + std::to_string(rows[i].util) +
            " load=" + std::to_string(rows[i].load) + "/" + std::to_string(rows[i].cap) +
            " active=" + std::to_string(rows[i].active));
    }
    return lines;
}
