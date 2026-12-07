#include "app.hpp"

std::vector<std::string> cmd_stats(Store &store, const std::vector<std::string> &args) {
    if (!args.empty()) {
        return {"ERR ARG"};
    }
    int count = static_cast<int>(store.items.size());
    int totalRuns = 0;
    int qualitySum = 0;
    Item *leader = nullptr;
    for (size_t i = 0; i < store.items.size(); ++i) {
        Item &item = store.items[i];
        totalRuns += item.runs;
        qualitySum += item.quality;
        if (leader == nullptr) {
            leader = &item;
        } else if (item.quality > leader->quality) {
            leader = &item;
        } else if (item.quality == leader->quality && item.cost < leader->cost) {
            leader = &item;
        } else if (item.quality == leader->quality && item.cost == leader->cost &&
                   item.id < leader->id) {
            leader = &item;
        }
    }
    int mean = count > 0 ? qualitySum / count : 0;
    std::string top = leader == nullptr ? "-" : leader->id;
    return {"STATS count=" + std::to_string(count) + " runs=" +
            std::to_string(totalRuns) + " quality_sum=" +
            std::to_string(qualitySum) + " avg_quality=" +
            std::to_string(mean) + " top=" + top};
}
