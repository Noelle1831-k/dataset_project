#include "app.hpp"

std::vector<Row> collect_rows(const Empire &emp) {
    std::vector<Row> rows;
    for (int i = 0; i < BUILDING_COUNT; ++i) {
        if (emp.buildings[i] > 0) {
            Row row;
            row.key = BUILDING_ORDER[i];
            row.count = emp.buildings[i];
            rows.push_back(row);
        }
    }
    for (int i = 0; i < UNIT_COUNT; ++i) {
        if (emp.units[i] > 0) {
            Row row;
            row.key = UNIT_ORDER[i];
            row.count = emp.units[i];
            rows.push_back(row);
        }
    }
    return rows;
}

bool row_before(const Row &lhs, const Row &rhs) {
    if (lhs.count != rhs.count) {
        return lhs.count > rhs.count;
    }
    return lhs.key < rhs.key;
}

std::vector<Row> sort_rows(std::vector<Row> rows) {
    size_t i = 1;
    while (i < rows.size()) {
        size_t j = i;
        while (j > 0 && row_before(rows[j], rows[j - 1])) {
            Row hold = rows[j];
            rows[j] = rows[j - 1];
            rows[j - 1] = hold;
            j -= 1;
        }
        i += 1;
    }
    return rows;
}

std::vector<Row> top_k(const Empire &emp, long long k) {
    std::vector<Row> rows = sort_rows(collect_rows(emp));
    if (k < static_cast<long long>(rows.size())) {
        rows.resize(static_cast<size_t>(k));
    }
    return rows;
}

Row strongest(const Empire &emp) {
    std::vector<Row> rows = collect_rows(emp);
    Row best;
    best.key = "";
    best.count = 0;
    if (rows.empty()) {
        return best;
    }
    best = rows[0];
    for (size_t i = 1; i < rows.size(); ++i) {
        if (row_before(rows[i], best)) {
            best = rows[i];
        }
    }
    return best;
}
