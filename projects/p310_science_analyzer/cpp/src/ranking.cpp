#include "app.hpp"

#include <algorithm>
#include <cstdlib>

namespace {

bool descendingOrder(const Item &a, const Item &b) {
    if (a.value != b.value) {
        return a.value > b.value;
    }
    return a.ident < b.ident;
}

bool ascendingOrder(const Item &a, const Item &b) {
    if (a.value != b.value) {
        return a.value < b.value;
    }
    return a.ident < b.ident;
}

}  // namespace

void rankSortDescending(std::vector<Item> &items) {
    std::stable_sort(items.begin(), items.end(), descendingOrder);
}

void rankSortAscending(std::vector<Item> &items) {
    std::stable_sort(items.begin(), items.end(), ascendingOrder);
}

std::vector<Item> rankByDeviation(const std::vector<Item> &items,
                                  long long center) {
    std::vector<Item> ranked = items;
    std::stable_sort(ranked.begin(), ranked.end(), [center](const Item &a, const Item &b) {
        long long left = std::llabs(a.value - center);
        long long right = std::llabs(b.value - center);
        if (left != right) {
            return left > right;
        }
        return a.ident < b.ident;
    });
    return ranked;
}

std::vector<Item> rankTopK(std::vector<Item> items, long long count) {
    if (count <= 0) {
        return {};
    }
    rankSortDescending(items);
    if (static_cast<std::size_t>(count) >= items.size()) {
        return items;
    }
    items.resize(static_cast<std::size_t>(count));
    return items;
}
