#include "app.hpp"

#include <algorithm>

long long squared_distance(const Row &row, int x1, int x2) {
    long long dx = row.x1 - x1;
    long long dy = row.x2 - x2;
    return dx * dx + dy * dy;
}

std::vector<Neighbor> nearest(const Store &store, int x1, int x2, int k) {
    std::vector<Row> rows = store_rows(store);
    std::vector<Neighbor> candidates;
    for (std::size_t pos = 0; pos < rows.size(); ++pos) {
        Neighbor item;
        item.id = rows[pos].id;
        item.y = rows[pos].y;
        item.distance = squared_distance(rows[pos], x1, x2);
        candidates.push_back(item);
    }
    std::sort(candidates.begin(), candidates.end(),
              [](const Neighbor &left, const Neighbor &right) {
                  if (left.distance != right.distance) {
                      return left.distance < right.distance;
                  }
                  return left.id < right.id;
              });
    int limit = k;
    if (limit > static_cast<int>(candidates.size())) {
        limit = static_cast<int>(candidates.size());
    }
    candidates.resize(static_cast<std::size_t>(limit));
    return candidates;
}

int lower_median(const std::vector<Neighbor> &neighbors) {
    if (neighbors.empty()) {
        return 0;
    }
    std::vector<int> targets;
    for (std::size_t pos = 0; pos < neighbors.size(); ++pos) {
        targets.push_back(static_cast<int>(neighbors[pos].y));
    }
    std::sort(targets.begin(), targets.end());
    std::size_t middle = (targets.size() - 1) / 2;
    return targets[middle];
}

std::string prediction_reply(const Store &store, int k, int x1, int x2) {
    std::vector<Neighbor> chosen = nearest(store, x1, x2, k);
    if (chosen.empty()) {
        return "ERR EMPTY";
    }
    int value = lower_median(chosen);
    std::string ids;
    for (std::size_t pos = 0; pos < chosen.size(); ++pos) {
        if (pos > 0) {
            ids += " ";
        }
        ids += std::to_string(chosen[pos].id);
    }
    return "OK pred=" + std::to_string(value) + " n=" +
           std::to_string(chosen.size()) + " ids=" + ids;
}
