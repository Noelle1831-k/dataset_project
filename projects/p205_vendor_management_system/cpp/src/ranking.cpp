#include "app.hpp"

bool compare_rows(const Vendor *left, const Vendor *right) {
    if (left->score != right->score) {
        return left->score > right->score;
    }
    if (left->spend != right->spend) {
        return left->spend > right->spend;
    }
    return left->id < right->id;
}

void sort_rows(std::vector<Vendor *> &rows) {
    std::size_t index = 1;
    while (index < rows.size()) {
        Vendor *current = rows[index];
        std::size_t hole = index;
        while (hole > 0 && compare_rows(current, rows[hole - 1])) {
            rows[hole] = rows[hole - 1];
            hole -= 1;
        }
        rows[hole] = current;
        index += 1;
    }
}

std::vector<Vendor *> top_vendors(Store &store, int limit, bool filtered,
                                  const std::string &tier) {
    std::vector<Vendor *> rows;
    std::vector<int> ids = store_ids(store);
    for (std::size_t index = 0; index < ids.size(); ++index) {
        Vendor *vendor = store_get(store, ids[index]);
        if (filtered && vendor->tier != tier) {
            continue;
        }
        rows.push_back(vendor);
    }
    sort_rows(rows);
    if (limit >= 0 && limit < static_cast<int>(rows.size())) {
        rows.resize(static_cast<std::size_t>(limit));
    }
    return rows;
}
