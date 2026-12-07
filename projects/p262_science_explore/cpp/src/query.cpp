#include "app.hpp"

#include <algorithm>

std::vector<std::string> cmd_query(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 3) {
        return {"ERR ARG"};
    }
    int only = -1;
    if (args[0] != "ALL") {
        only = field_index(args[0]);
        if (only < 0) {
            return {"ERR FIELD"};
        }
    }
    int minimum = 0;
    int maximum = 0;
    if (!parse_bounded(args[1], 0, 100, minimum) ||
        !parse_bounded(args[2], 0, 100000, maximum)) {
        return {"ERR RANGE"};
    }
    std::vector<Item *> matched;
    for (size_t i = 0; i < store.items.size(); ++i) {
        Item &item = store.items[i];
        if (only >= 0 && item.field != only) {
            continue;
        }
        if (item.quality < minimum || item.cost > maximum) {
            continue;
        }
        matched.push_back(&item);
    }
    std::sort(matched.begin(), matched.end(), [](Item *left, Item *right) {
        return left->id < right->id;
    });
    std::vector<std::string> lines;
    lines.push_back("QUERY " + std::to_string(matched.size()));
    for (size_t i = 0; i < matched.size(); ++i) {
        Item *item = matched[i];
        lines.push_back("ITEM " + item->id + " " + field_name(item->field) + " " +
                        std::to_string(item->quality) + " " +
                        std::to_string(item->cost) + " " +
                        std::to_string(item->runs) + " " +
                        std::to_string(item->last));
    }
    lines.push_back("END");
    return lines;
}
