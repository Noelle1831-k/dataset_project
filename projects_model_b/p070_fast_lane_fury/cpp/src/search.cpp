#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
i64 best_value(const Racer& racer) {
    return racer.best > 0 ? racer.best : 1000000000LL;
}

bool rank_less(const Racer& left, const Racer& right, const string& mode) {
    if (mode == "id") return left.ident < right.ident;
    i64 primary = 0;
    if (mode == "best") primary = best_value(left) - best_value(right);
    else if (mode == "speed") primary = right.speed - left.speed;
    else if (mode == "grip") primary = right.grip - left.grip;
    else primary = right.points - left.points;
    if (primary != 0) return primary < 0;
    return left.ident < right.ident;
}
}  // namespace

vector<Racer> engine::srch_apply_filter(const vector<Racer>& racers, i64 min_speed,
                                        const optional<string>& car, i64 top,
                                        const string& sort_key) {
    vector<Racer> selected;
    for (const Racer& racer : racers) {
        if (racer.speed < min_speed) continue;
        if (car.has_value() && racer.car != car.value()) continue;
        selected.push_back(racer);
    }
    sort(selected.begin(), selected.end(), [&](const Racer& left, const Racer& right) {
        return rank_less(left, right, sort_key);
    });
    if (top > 0 && static_cast<i64>(selected.size()) > top) {
        selected.resize(static_cast<size_t>(top));
    }
    return selected;
}
