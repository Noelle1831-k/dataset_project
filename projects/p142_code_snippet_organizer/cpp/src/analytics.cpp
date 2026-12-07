#include "app.hpp"

#include <algorithm>

namespace app {

int median_size(std::vector<int> sizes) {
    if (sizes.empty()) {
        return 0;
    }
    std::sort(sizes.begin(), sizes.end());
    int index = (static_cast<int>(sizes.size()) - 1) / 2;
    return sizes[static_cast<size_t>(index)];
}

std::vector<int> catalog_stats(Store &store) {
    int count = store.count();
    int sum_size = 0;
    int sum_uses = 0;
    std::vector<int> sizes;
    for (const auto &item : store.items) {
        sum_size += item.size;
        sum_uses += item.uses;
        sizes.push_back(item.size);
    }
    int avg = count > 0 ? sum_size / count : 0;
    int med = median_size(sizes);
    return {count, sum_size, avg, med, sum_uses,
        store.unique_languages(), store.unique_tags()};
}

std::string format_stats(const std::vector<int> &values) {
    std::string line = "STAT";
    for (int value : values) {
        line += " " + std::to_string(value);
    }
    return line;
}

}
