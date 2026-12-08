#include "common.hpp"

using namespace std;
using namespace engine;

RankedRows engine::rank_rivals(const Snapshot &rivals, i64 top,
                               const optional<string> &car, i64 minimum) {
    vector<Rival> selected;
    for (const auto &entry : rivals) {
        const Rival &rival = entry.second;
        if (rival.runs < 1 || rival.total < minimum) continue;
        if (car.has_value() && rival.car != *car) continue;
        selected.push_back(rival);
    }
    sort(selected.begin(), selected.end(), [](const Rival &left, const Rival &right) {
        if (left.total != right.total) return left.total > right.total;
        if (left.best != right.best) return left.best > right.best;
        return left.id < right.id;
    });
    RankedRows ranked;
    ranked.eligible = selected.size();
    if (static_cast<size_t>(top) < selected.size()) {
        selected.resize(static_cast<size_t>(top));
    }
    ranked.rows = std::move(selected);
    return ranked;
}
