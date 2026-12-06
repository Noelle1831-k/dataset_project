#include "app.hpp"

#include <algorithm>
#include <cstddef>

namespace {
bool higher(const std::pair<std::string, long long> &left,
            const std::pair<std::string, long long> &right) {
    if (left.second != right.second) {
        return left.second > right.second;
    }
    return left.first < right.first;
}
}  // namespace

std::vector<std::pair<std::string, long long> > rankedCategories(const Store &store) {
    std::vector<std::pair<std::string, long long> > ranked;
    std::map<std::string, long long> totals = spendByCategory(store);
    for (std::map<std::string, long long>::const_iterator it = totals.begin();
         it != totals.end(); ++it) {
        ranked.push_back(std::make_pair(it->first, it->second));
    }
    std::sort(ranked.begin(), ranked.end(), higher);
    return ranked;
}

std::vector<std::string> cmdRank(Store &store, const std::vector<std::string> &args) {
    std::vector<std::string> lines;
    if (args.size() != 1) {
        lines.push_back("ERR ARG_COUNT");
        return lines;
    }
    long long limit = 0;
    if (!parseCount(args[0], 1, 50, limit)) {
        lines.push_back("ERR K");
        return lines;
    }
    std::vector<std::pair<std::string, long long> > ranked = rankedCategories(store);
    std::size_t take = static_cast<std::size_t>(limit);
    if (take > ranked.size()) {
        take = ranked.size();
    }
    lines.push_back("RANK " + std::to_string(take));
    std::size_t index = 0;
    while (index < take) {
        lines.push_back("R " + std::to_string(index + 1) + " " + ranked[index].first +
                        " " + std::to_string(ranked[index].second));
        index += 1;
    }
    return lines;
}
