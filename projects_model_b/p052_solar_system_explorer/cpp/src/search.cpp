#include "common.hpp"

using namespace std;
using namespace engine;

vector<Mission> engine::filter_missions(const vector<Mission> &missions, const string *body) {
    if (body == nullptr) return missions;
    vector<Mission> selected;
    for (const Mission &mission : missions) {
        if (mission.at == *body) selected.push_back(mission);
    }
    return selected;
}

static i64 primary_value(const Mission &mission, const string &sort_key) {
    if (sort_key == "FUEL") return mission.fuel;
    if (sort_key == "HULL") return mission.hull;
    return mission.science;
}

vector<Mission> engine::rank_missions(const vector<Mission> &missions, const string &sort_key,
                                      bool descending, size_t top) {
    vector<Mission> ordered = missions;
    sort(ordered.begin(), ordered.end(), [&](const Mission &left, const Mission &right) {
        if (sort_key == "ID") {
            if (left.mid == right.mid) return false;
            return descending ? left.mid > right.mid : left.mid < right.mid;
        }
        const i64 left_value = primary_value(left, sort_key);
        const i64 right_value = primary_value(right, sort_key);
        if (left_value != right_value) return descending ? left_value > right_value : left_value < right_value;
        return left.mid < right.mid;
    });
    if (ordered.size() > top) ordered.resize(top);
    return ordered;
}
