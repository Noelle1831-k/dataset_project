#include "common.hpp"

using namespace std;
using namespace engine;

static int compare_primary(const Layer &left, const Layer &right, const string &key, bool descending) {
    int ascending = 0;
    if (key == "id") {
        if (left.layer_id < right.layer_id) ascending = -1;
        else if (left.layer_id > right.layer_id) ascending = 1;
    } else {
        const i64 a = key == "z" ? left.z : left.coverage;
        const i64 b = key == "z" ? right.z : right.coverage;
        if (a < b) ascending = -1;
        else if (a > b) ascending = 1;
    }
    return descending ? -ascending : ascending;
}

vector<Layer> engine::filter_layers(const Registry &registry, const FilterOptions &options) {
    vector<Layer> selected;
    for (const auto &row : registry.all()) {
        const Layer &layer = row.second;
        if (layer.coverage < options.minimum || layer.coverage > options.maximum) continue;
        if (options.has_z && layer.z != options.z) continue;
        if (options.has_id && layer.layer_id != options.layer_id) continue;
        selected.push_back(layer);
    }
    sort(selected.begin(), selected.end(), [&options](const Layer &left, const Layer &right) {
        int primary = compare_primary(left, right, options.sort_key, options.descending);
        if (primary != 0) return primary < 0;
        if (left.z != right.z) return left.z < right.z;
        return left.layer_id < right.layer_id;
    });
    if (static_cast<i64>(selected.size()) > options.limit) selected.resize(options.limit);
    return selected;
}

vector<Layer> engine::leaderboard(const Registry &registry, i64 top_count) {
    vector<Layer> ranked;
    for (const auto &row : registry.all()) ranked.push_back(row.second);
    sort(ranked.begin(), ranked.end(), [](const Layer &left, const Layer &right) {
        if (left.coverage != right.coverage) return left.coverage > right.coverage;
        if (left.z != right.z) return left.z < right.z;
        return left.layer_id < right.layer_id;
    });
    const i64 keep = min<i64>(top_count, static_cast<i64>(ranked.size()));
    if (keep < static_cast<i64>(ranked.size())) ranked.resize(keep);
    return ranked;
}
