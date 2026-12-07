#include "app.hpp"

#include <algorithm>

namespace paintpal {
namespace ranking {

long long metric_value(const Store &state, const Item &item, const std::string &metric) {
    long long area = store::clipped_area(state, item);
    if (metric == "area") {
        return area;
    }
    if (metric == "weight") {
        return area * static_cast<long long>(item.opacity);
    }
    if (metric == "opacity") {
        return item.opacity;
    }
    return item.size;
}

std::vector<std::pair<long long, std::string>> ranked_items(
    const Store &state, const std::string &metric, int layer) {
    std::vector<std::pair<long long, std::string>> candidates;
    std::vector<const Item *> items = store::all_items(state);
    for (std::size_t i = 0; i < items.size(); i += 1) {
        const Item &item = *items[i];
        if (layer >= 0 && item.layer != layer) {
            continue;
        }
        candidates.push_back(std::make_pair(metric_value(state, item, metric), item.id));
    }
    std::sort(candidates.begin(), candidates.end(),
              [](const std::pair<long long, std::string> &left,
                 const std::pair<long long, std::string> &right) {
        if (left.first != right.first) {
            return left.first > right.first;
        }
        return left.second < right.second;
    });
    return candidates;
}

std::vector<std::pair<long long, std::string>> top_items(
    const Store &state, const std::string &metric, int k, int layer) {
    std::vector<std::pair<long long, std::string>> values =
        ranked_items(state, metric, layer);
    if (static_cast<int>(values.size()) > k) {
        values.resize(static_cast<std::size_t>(k));
    }
    return values;
}

std::vector<std::string> handle_top(Store &state, const std::vector<std::string> &args) {
    if (args.size() != 3) {
        return {"ERR SYNTAX"};
    }
    const std::string &metric = args[0];
    if (metric != "area" && metric != "weight" &&
        metric != "opacity" && metric != "size") {
        return {"ERR VALUE"};
    }
    int k = 0;
    int layer = 0;
    std::string err;
    if (!parser::int_in(args[1], 1, 100, k, err)) {
        return {err};
    }
    if (!parser::parse_filter_layer(args[2], layer, err)) {
        return {err};
    }
    std::vector<std::pair<long long, std::string>> values =
        top_items(state, metric, k, layer);
    std::vector<std::string> rows;
    rows.push_back(std::to_string(values.size()));
    for (std::size_t i = 0; i < values.size(); i += 1) {
        rows.push_back(std::to_string(i + 1) + " " + values[i].second + " " +
                       std::to_string(values[i].first));
    }
    return rows;
}

}
}
