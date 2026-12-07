#include "app.hpp"

#include <algorithm>

std::vector<std::string> cmd_rank(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 2) {
        return {"ERR ARG"};
    }
    int only = -1;
    if (args[0] != "ALL") {
        only = field_index(args[0]);
        if (only < 0) {
            return {"ERR FIELD"};
        }
    }
    int limit = 0;
    if (!parse_bounded(args[1], 1, 100, limit)) {
        return {"ERR RANGE"};
    }
    std::vector<Item *> chosen;
    for (size_t i = 0; i < store.items.size(); ++i) {
        Item &item = store.items[i];
        if (only >= 0 && item.field != only) {
            continue;
        }
        chosen.push_back(&item);
    }
    std::sort(chosen.begin(), chosen.end(), [](Item *left, Item *right) {
        int leftScore = left->quality * 100 - left->cost;
        int rightScore = right->quality * 100 - right->cost;
        if (leftScore != rightScore) {
            return leftScore > rightScore;
        }
        if (left->cost != right->cost) {
            return left->cost < right->cost;
        }
        return left->id < right->id;
    });
    size_t shown = chosen.size();
    if (shown > static_cast<size_t>(limit)) {
        shown = static_cast<size_t>(limit);
    }
    std::vector<std::string> lines;
    lines.push_back("RANK " + std::to_string(shown));
    for (size_t i = 0; i < shown; ++i) {
        Item *item = chosen[i];
        int score = item->quality * 100 - item->cost;
        lines.push_back("TOP " + std::to_string(i + 1) + " " + item->id + " " +
                        std::to_string(score));
    }
    lines.push_back("END");
    return lines;
}
