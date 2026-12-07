#include "app.hpp"

namespace paintpal {
namespace query {

std::string item_row(const Item &item) {
    return item.id + " " + std::to_string(item.layer) + " " + std::to_string(item.x) +
           " " + std::to_string(item.y) + " " + std::to_string(item.w) + " " +
           std::to_string(item.h) + " " + item.color + " " + item.brush + " " +
           std::to_string(item.size) + " " + std::to_string(item.opacity) + " " +
           item.blend;
}

std::vector<std::string> query_list(Store &state, const std::vector<std::string> &args) {
    if (args.size() != 4) {
        return {"ERR SYNTAX"};
    }
    int layer = 0;
    std::string blend;
    std::string err;
    if (!parser::parse_filter_layer(args[0], layer, err)) {
        return {err};
    }
    if (!parser::parse_filter_blend(args[1], blend, err)) {
        return {err};
    }
    int low = 0;
    int high = 0;
    if (!parser::int_in(args[2], 0, 100, low, err)) {
        return {err};
    }
    if (!parser::int_in(args[3], 0, 100, high, err)) {
        return {err};
    }
    if (low > high) {
        return {"ERR RANGE"};
    }
    std::vector<std::string> rows;
    std::vector<const Item *> items = store::all_items(state);
    for (std::size_t i = 0; i < items.size(); i += 1) {
        const Item &item = *items[i];
        if (layer >= 0 && item.layer != layer) {
            continue;
        }
        if (blend != "ALL" && item.blend != blend) {
            continue;
        }
        if (item.opacity < low || item.opacity > high) {
            continue;
        }
        rows.push_back(item_row(item));
    }
    std::vector<std::string> result;
    result.push_back(std::to_string(rows.size()));
    for (std::size_t i = 0; i < rows.size(); i += 1) {
        result.push_back(rows[i]);
    }
    return result;
}

std::vector<std::string> handle_query(Store &state, const std::vector<std::string> &args) {
    if (args.empty()) {
        return {"ERR SYNTAX"};
    }
    if (args[0] == "LIST") {
        std::vector<std::string> rest(args.begin() + 1, args.end());
        return query_list(state, rest);
    }
    return {"ERR SYNTAX"};
}

}
}
