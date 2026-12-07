#include "common.hpp"

namespace engine {
using namespace std;

vector<Item> filterItems(const Registry &registry, i64 minStock,
                         i64 maxStock, const string &sortKey,
                         size_t top) {
    vector<Item> matches = registry.sortedItems();
    matches.erase(remove_if(matches.begin(), matches.end(),
                            [minStock, maxStock](const Item &item) {
                                return item.stock < minStock ||
                                       item.stock > maxStock;
                            }),
                  matches.end());
    if (sortKey == "stock") {
        sort(matches.begin(), matches.end(), [](const Item &left, const Item &right) {
            if (left.stock != right.stock) {
                return left.stock > right.stock;
            }
            return left.sku < right.sku;
        });
    } else if (sortKey == "value") {
        sort(matches.begin(), matches.end(), [](const Item &left, const Item &right) {
            if (left.value() != right.value()) {
                return left.value() > right.value();
            }
            return left.sku < right.sku;
        });
    }
    if (matches.size() > top) {
        matches.resize(top);
    }
    return matches;
}

vector<pair<i64, const Item *>> leaderboard(const Registry &registry, size_t top) {
    vector<pair<i64, const Item *>> ranked;
    for (const auto &entry : registry.items) {
        ranked.push_back(make_pair(serviceScore(entry.second), &entry.second));
    }
    sort(ranked.begin(), ranked.end(),
         [](const pair<i64, const Item *> &left,
            const pair<i64, const Item *> &right) {
             if (left.first != right.first) {
                 return left.first > right.first;
             }
             if (left.second->sold != right.second->sold) {
                 return left.second->sold > right.second->sold;
             }
             return left.second->sku < right.second->sku;
         });
    if (ranked.size() > top) {
        ranked.resize(top);
    }
    return ranked;
}

}  // namespace engine
