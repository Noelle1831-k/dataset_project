#include "app.hpp"

#include <algorithm>
#include <cstddef>

namespace {
bool before(const std::pair<std::string, Item> &left,
            const std::pair<std::string, Item> &right) {
    if (left.second.date != right.second.date) {
        return left.second.date < right.second.date;
    }
    return left.first < right.first;
}
}  // namespace

std::vector<std::pair<std::string, Item> > sortedItems(const Store &store) {
    std::vector<std::pair<std::string, Item> > pairs;
    for (std::map<std::string, Item>::const_iterator it = store.items.begin();
         it != store.items.end(); ++it) {
        pairs.push_back(std::make_pair(it->first, it->second));
    }
    std::sort(pairs.begin(), pairs.end(), before);
    return pairs;
}

std::vector<std::pair<std::string, Item> > filterItems(const Store &store,
                                                       const std::string &category,
                                                       long long low, long long high) {
    std::vector<std::pair<std::string, Item> > selected;
    std::vector<std::pair<std::string, Item> > pairs = sortedItems(store);
    for (std::size_t i = 0; i < pairs.size(); i += 1) {
        const Item &item = pairs[i].second;
        if (!category.empty() && item.cat != category) {
            continue;
        }
        if (item.amount < low || item.amount > high) {
            continue;
        }
        selected.push_back(pairs[i]);
    }
    return selected;
}

std::vector<std::string> cmdList(Store &store, const std::vector<std::string> &args) {
    std::vector<std::string> lines;
    std::string category;
    long long low = 0;
    long long high = 1000000000LL;
    if (args.size() == 1) {
        if (!validCategory(args[0])) {
            lines.push_back("ERR CAT");
            return lines;
        }
        category = args[0];
    } else if (args.size() == 3) {
        if (!validCategory(args[0])) {
            lines.push_back("ERR CAT");
            return lines;
        }
        category = args[0];
        if (!parseAmount(args[1], low)) {
            lines.push_back("ERR AMOUNT");
            return lines;
        }
        if (!parseAmount(args[2], high)) {
            lines.push_back("ERR AMOUNT");
            return lines;
        }
        if (low > high) {
            lines.push_back("ERR RANGE");
            return lines;
        }
    } else if (!args.empty()) {
        lines.push_back("ERR ARG_COUNT");
        return lines;
    }
    std::vector<std::pair<std::string, Item> > picked =
        filterItems(store, category, low, high);
    lines.push_back("LIST " + std::to_string(picked.size()));
    for (std::size_t i = 0; i < picked.size(); i += 1) {
        lines.push_back("E " + picked[i].first + " " + picked[i].second.cat + " " +
                        std::to_string(picked[i].second.amount) + " " +
                        std::to_string(picked[i].second.date));
    }
    return lines;
}

std::map<std::string, long long> spendByCategory(const Store &store) {
    std::map<std::string, long long> totals;
    for (std::map<std::string, Item>::const_iterator it = store.items.begin();
         it != store.items.end(); ++it) {
        totals[it->second.cat] += it->second.amount;
    }
    return totals;
}
