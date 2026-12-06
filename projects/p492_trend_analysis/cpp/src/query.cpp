#include "app.hpp"

int compare_score_rows(const Item *left, const Item *right) {
    if (left->score > right->score) {
        return -1;
    }
    if (left->score < right->score) {
        return 1;
    }
    if (left->id < right->id) {
        return -1;
    }
    if (left->id > right->id) {
        return 1;
    }
    return 0;
}

static bool score_before(const Item *left, const Item *right) {
    return compare_score_rows(left, right) < 0;
}

void sort_rows(std::vector<Item *> &rows) {
    std::sort(rows.begin(), rows.end(), score_before);
}

std::vector<Item *> score_order(Store &store) {
    std::vector<Item *> rows = all_items(store);
    sort_rows(rows);
    return rows;
}

std::vector<Item *> range_scan(Store &store, long long lo, long long hi) {
    std::vector<Item *> rows;
    std::vector<Item *> items = all_items(store);
    for (std::size_t idx = 0; idx < items.size(); idx += 1) {
        Item *item = items[idx];
        if (item->score < lo) {
            continue;
        }
        if (item->score > hi) {
            continue;
        }
        rows.push_back(item);
    }
    sort_rows(rows);
    return rows;
}

std::vector<Item *> by_category(Store &store, const std::string &cat) {
    std::vector<Item *> rows;
    std::vector<Item *> items = all_items(store);
    for (std::size_t idx = 0; idx < items.size(); idx += 1) {
        if (items[idx]->cat == cat) {
            rows.push_back(items[idx]);
        }
    }
    sort_rows(rows);
    return rows;
}

long long match_count(const std::vector<Item *> &rows) {
    return static_cast<long long>(rows.size());
}

std::vector<long long> dense_rank(const std::vector<Item *> &rows, long long (*key_fn)(const Item *)) {
    std::vector<long long> ranks;
    std::size_t pos = 0;
    while (pos < rows.size()) {
        if (pos == 0) {
            ranks.push_back(1);
        } else {
            const Item *prev = rows[pos - 1];
            const Item *cur = rows[pos];
            if (key_fn(cur) == key_fn(prev)) {
                ranks.push_back(ranks[pos - 1]);
            } else {
                ranks.push_back(static_cast<long long>(pos) + 1);
            }
        }
        pos += 1;
    }
    return ranks;
}
