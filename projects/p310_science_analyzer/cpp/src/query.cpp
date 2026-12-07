#include "app.hpp"

std::vector<std::string> itemLines(const std::vector<Item> &items) {
    std::vector<std::string> lines;
    for (const Item &item : items) {
        lines.push_back("ITEM " + item.ident + " " + std::to_string(item.value));
    }
    return lines;
}

std::vector<std::string> queryList(Store &store, const std::string &metric) {
    std::vector<Item> items = storeForMetric(store, metric);
    rankSortDescending(items);
    std::vector<std::string> lines;
    lines.push_back("LIST " + std::to_string(items.size()));
    std::vector<std::string> detail = itemLines(items);
    lines.insert(lines.end(), detail.begin(), detail.end());
    return lines;
}

std::vector<std::string> queryRank(Store &store, const std::string &metric,
                                   long long count) {
    std::vector<Item> items = storeForMetric(store, metric);
    std::vector<Item> chosen = rankTopK(items, count);
    std::vector<std::string> lines;
    lines.push_back("RANK " + std::to_string(chosen.size()));
    std::vector<std::string> detail = itemLines(chosen);
    lines.insert(lines.end(), detail.begin(), detail.end());
    return lines;
}
