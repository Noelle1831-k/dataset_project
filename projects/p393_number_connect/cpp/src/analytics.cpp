#include "app.hpp"

bool analytics_complete(const Store &store) {
    if (!store.initialized) {
        return false;
    }
    return static_cast<int>(store.path.size()) == store.target;
}

int analytics_score(const Store &store) {
    int length = static_cast<int>(store.path.size());
    int total = 100 * length + store.path_sum();
    if (analytics_complete(store)) {
        total += 1000;
    }
    return total;
}

int analytics_placed(const Store &store) {
    return query_count_occupied(store);
}

int analytics_average(const Store &store) {
    int count = 0;
    int total = 0;
    for (int r = 1; r <= store.rows; r += 1) {
        for (int c = 1; c <= store.cols; c += 1) {
            int value = store.get(r, c);
            if (value > 0) {
                count += 1;
                total += value;
            }
        }
    }
    if (count == 0) {
        return 0;
    }
    return total / count;
}

std::vector<int> analytics_stats(const Store &store, const History &hist) {
    std::vector<int> values;
    values.push_back(store.rows);
    values.push_back(store.cols);
    values.push_back(store.target);
    values.push_back(analytics_placed(store));
    values.push_back(static_cast<int>(store.path.size()));
    values.push_back(hist.steps);
    values.push_back(hist.undos);
    values.push_back(analytics_score(store));
    values.push_back(analytics_complete(store) ? 1 : 0);
    values.push_back(analytics_average(store));
    return values;
}
