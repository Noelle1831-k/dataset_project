#include "app.hpp"

static bool rank_less(const Entry &left, const Entry &right) {
    if (left.minutes != right.minutes) {
        return left.minutes > right.minutes;
    }
    if (left.category != right.category) {
        return left.category < right.category;
    }
    return left.entry_id < right.entry_id;
}

std::vector<Entry> select_top(const Store &store, int limit, const std::string &category,
                              bool has_filter) {
    std::vector<Entry> pool;
    std::vector<Entry> ordered = store.entries_by_id();
    for (std::size_t index = 0; index < ordered.size(); ++index) {
        if (has_filter && ordered[index].category != category) {
            continue;
        }
        pool.push_back(ordered[index]);
    }
    std::sort(pool.begin(), pool.end(), rank_less);
    if (limit <= 0) {
        pool.clear();
        return pool;
    }
    if (static_cast<int>(pool.size()) > limit) {
        pool.resize(static_cast<std::size_t>(limit));
    }
    return pool;
}
