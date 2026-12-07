#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
bool matches(const Province &province, const FilterSet &filters) {
    if (filters.has_owner && province.owner != filters.owner) return false;
    if (filters.has_terrain && province.terrain != filters.terrain) return false;
    if (filters.has_status && province_status(province) != filters.status) return false;
    if (filters.has_min_garrison && province.garrison < filters.min_garrison) return false;
    return true;
}
}

vector<Province> engine::filter_provinces(const Registry &registry, const FilterSet &filters) {
    vector<Province> selected;
    for (const auto &entry : registry.provinces) {
        if (matches(entry.second, filters)) selected.push_back(entry.second);
    }
    sort(selected.begin(), selected.end(), [](const Province &left, const Province &right) {
        return left.index < right.index;
    });
    return selected;
}

vector<OwnerRank> engine::collect_rankings(const Registry &registry) {
    vector<OwnerRank> rankings;
    for (const string &owner : registry.owner_names()) {
        OwnerRank row;
        row.owner = owner;
        for (const auto &entry : registry.provinces) {
            if (entry.second.owner != owner) continue;
            row.provinces += 1;
            row.garrison += entry.second.garrison;
            row.score += entry.second.value * 10;
        }
        for (const auto &entry : registry.armies) {
            if (entry.second.owner != owner) continue;
            row.armies += 1;
            row.strength += entry.second.strength;
            row.score += entry.second.strength * 3;
        }
        row.score += row.provinces * 2;
        rankings.push_back(row);
    }
    sort(rankings.begin(), rankings.end(), [](const OwnerRank &left, const OwnerRank &right) {
        if (left.score != right.score) return left.score > right.score;
        return left.owner < right.owner;
    });
    return rankings;
}

vector<OwnerRank> engine::apply_top(const vector<OwnerRank> &rankings, i64 top) {
    if (top == 0) return rankings;
    size_t amount = min(static_cast<size_t>(top), rankings.size());
    return vector<OwnerRank>(rankings.begin(), rankings.begin() + static_cast<ptrdiff_t>(amount));
}
