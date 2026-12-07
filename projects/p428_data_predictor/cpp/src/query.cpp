#include "app.hpp"

#include <algorithm>

bool in_range(const Row &row, int low, int high) {
    return row.y >= low && row.y <= high;
}

std::vector<Row> query_range(const Store &store, int low, int high) {
    std::vector<Row> rows = store_rows(store);
    std::vector<Row> matches;
    for (std::size_t pos = 0; pos < rows.size(); ++pos) {
        if (in_range(rows[pos], low, high)) {
            matches.push_back(rows[pos]);
        }
    }
    std::sort(matches.begin(), matches.end(),
              [](const Row &left, const Row &right) {
                  return left.id < right.id;
              });
    return matches;
}

std::string query_reply(const std::vector<Row> &rows) {
    std::string ids;
    for (std::size_t pos = 0; pos < rows.size(); ++pos) {
        if (pos > 0) {
            ids += " ";
        }
        ids += std::to_string(rows[pos].id);
    }
    return "OK n=" + std::to_string(rows.size()) + " ids=" + ids;
}

std::vector<int> row_ids(const std::vector<Row> &rows) {
    std::vector<int> ids;
    for (std::size_t pos = 0; pos < rows.size(); ++pos) {
        ids.push_back(rows[pos].id);
    }
    return ids;
}
