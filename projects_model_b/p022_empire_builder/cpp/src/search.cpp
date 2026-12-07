#include "common.hpp"
using namespace std;
using namespace engine;

vector<Building> engine::srch_filter(const Registry &registry, const string *kind, int min_level) {
    vector<Building> matches;
    for (const auto &entry : registry.buildings) {
        const Building &item = entry.second;
        if (kind != nullptr && item.type != *kind) continue;
        if (item.level < min_level) continue;
        matches.push_back(item);
    }
    sort(matches.begin(), matches.end(), [](const Building &left, const Building &right) {
        return left.id < right.id;
    });
    return matches;
}

vector<Building> engine::srch_rank(const Registry &registry, int top) {
    vector<Building> items = registry.ordered();
    sort(items.begin(), items.end(), [](const Building &left, const Building &right) {
        i64 left_score = dom_building_score(left);
        i64 right_score = dom_building_score(right);
        if (left_score != right_score) return left_score > right_score;
        return left.id < right.id;
    });
    if (static_cast<int>(items.size()) > top) items.resize(static_cast<size_t>(top));
    return items;
}

vector<Building> engine::srch_range(const Registry &registry, int low_level, int high_level) {
    vector<Building> result;
    for (const Building &item : registry.ordered()) {
        if (item.level >= low_level && item.level <= high_level) result.push_back(item);
    }
    return result;
}
