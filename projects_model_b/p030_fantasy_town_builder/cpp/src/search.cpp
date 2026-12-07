#include "common.hpp"

using namespace std;
using namespace engine;

static bool id_less(const Building& left, const Building& right) {
    return left.id < right.id;
}

vector<Building> SearchOps::filtered(const Registry& registry, const string& type, i64 tier) {
    vector<Building> rows;
    for (const Building& item : registry.all()) {
        if (type != "all" && item.type != type) {
            continue;
        }
        if (tier != 0 && item.tier != tier) {
            continue;
        }
        rows.push_back(item);
    }
    return rows;
}

vector<Building> SearchOps::ordered(vector<Building> rows, const string& key,
                                    bool descending) {
    stable_sort(rows.begin(), rows.end(), id_less);
    if (key == "id") {
        stable_sort(rows.begin(), rows.end(), [descending](const Building& left,
                                                           const Building& right) {
            return descending ? left.id > right.id : left.id < right.id;
        });
    } else if (key == "tier") {
        stable_sort(rows.begin(), rows.end(), [descending](const Building& left,
                                                           const Building& right) {
            return descending ? left.tier > right.tier : left.tier < right.tier;
        });
    } else {
        stable_sort(rows.begin(), rows.end(), [descending](const Building& left,
                                                           const Building& right) {
            const i64 a = dom_value(left);
            const i64 b = dom_value(right);
            return descending ? a > b : a < b;
        });
    }
    return rows;
}

vector<Building> SearchOps::leaderboard(const Registry& registry, i64 limit) {
    vector<Building> rows = registry.all();
    stable_sort(rows.begin(), rows.end(), id_less);
    stable_sort(rows.begin(), rows.end(), [](const Building& left, const Building& right) {
        return dom_value(left) > dom_value(right);
    });
    stable_sort(rows.begin(), rows.end(), [](const Building& left, const Building& right) {
        return left.tier > right.tier;
    });
    if (limit >= 0 && static_cast<size_t>(limit) < rows.size()) {
        rows.resize(static_cast<size_t>(limit));
    }
    return rows;
}
