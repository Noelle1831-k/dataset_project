#include "app.hpp"

#include <algorithm>

std::vector<Item> rankedItems(const Store &store) {
    std::vector<Item> ranked;
    for (const Item &item : store.items) {
        ranked.push_back(item);
    }
    std::sort(ranked.begin(), ranked.end(), [](const Item &a, const Item &b) {
        if (a.risk != b.risk) {
            return a.risk > b.risk;
        }
        if (a.sev != b.sev) {
            return a.sev > b.sev;
        }
        return a.iid < b.iid;
    });
    return ranked;
}

std::vector<std::string> cmdTop(const Store &store, int k) {
    std::vector<Item> ranked = rankedItems(store);
    int limit = k;
    if (limit > static_cast<int>(ranked.size())) {
        limit = static_cast<int>(ranked.size());
    }
    std::vector<std::string> lines;
    lines.push_back("OK " + std::to_string(limit));
    for (int pos = 0; pos < limit; pos += 1) {
        const Item &item = ranked[static_cast<std::size_t>(pos)];
        lines.push_back("RANK " + std::to_string(pos + 1) + " " +
                        std::to_string(item.iid) + " " +
                        std::to_string(item.sev) + " " +
                        std::to_string(item.risk));
    }
    return lines;
}

int rankPosition(const Store &store, int iid) {
    std::vector<Item> ranked = rankedItems(store);
    for (std::size_t pos = 0; pos < ranked.size(); pos += 1) {
        if (ranked[pos].iid == iid) {
            return static_cast<int>(pos) + 1;
        }
    }
    return -1;
}
