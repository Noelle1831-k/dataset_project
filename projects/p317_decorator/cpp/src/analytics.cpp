#include "app.hpp"

#include <algorithm>
#include <set>

std::vector<std::string> run_stats(const Store &store) {
    std::vector<DecoRecord> records = store.all_records();
    std::size_t count = records.size();
    long long total = 0;
    int smallest = 0;
    int largest = 0;
    std::set<std::string> colors;
    std::vector<int> areas;
    for (const auto &record : records) {
        total += record.area;
        colors.insert(record.color);
        areas.push_back(record.area);
    }
    long long mean = 0;
    int median = 0;
    if (count > 0) {
        mean = total / static_cast<long long>(count);
        std::sort(areas.begin(), areas.end());
        median = areas[(count - 1) / 2];
        smallest = areas.front();
        largest = areas.back();
    }
    std::string line = "STATS " + std::to_string(count) + " " + std::to_string(store.assets.size()) + " " +
                       std::to_string(total) + " " + std::to_string(mean) + " " + std::to_string(median) + " " +
                       std::to_string(smallest) + " " + std::to_string(largest) + " " +
                       std::to_string(colors.size());
    return {line};
}
