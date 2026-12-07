#include "app.hpp"

long long medianValue(std::vector<int> values) {
    if (values.empty()) {
        return 0;
    }
    std::sort(values.begin(), values.end());
    std::size_t count = values.size();
    if (count % 2 == 1) {
        return values[count / 2];
    }
    return (static_cast<long long>(values[count / 2 - 1]) + values[count / 2]) / 2;
}

std::string busiestDev(const Store &store) {
    const Dev *best = NULL;
    std::map<std::string, Dev>::const_iterator it = store.devs.begin();
    while (it != store.devs.end()) {
        if (best == NULL || it->second.commits > best->commits) {
            best = &it->second;
        }
        ++it;
    }
    return best == NULL ? "-" : best->did;
}

std::string handleStats(Store &store, const std::vector<std::string> &tokens) {
    if (!expectCount(tokens, 1)) {
        return "ERR SYNTAX";
    }
    std::vector<int> sizes;
    std::map<std::string, CodeFile>::iterator it = store.files.begin();
    while (it != store.files.end()) {
        sizes.push_back(it->second.lines);
        ++it;
    }
    long long total = 0;
    for (std::size_t idx = 0; idx < sizes.size(); idx++) {
        total += sizes[idx];
    }
    long long mean = sizes.empty() ? 0 : total / static_cast<long long>(sizes.size());
    long long changed = store.totalChanged();
    long long churn = total > 0 ? (changed * 10000) / total : 0;
    return "STATS devs=" + std::to_string(store.devs.size()) + " files=" + std::to_string(sizes.size()) +
        " commits=" + std::to_string(store.totalCommits) + " lines=" + std::to_string(total) +
        " mean=" + std::to_string(mean) + " median=" + std::to_string(medianValue(sizes)) +
        " churn=" + std::to_string(churn) + " top=" + busiestDev(store);
}
