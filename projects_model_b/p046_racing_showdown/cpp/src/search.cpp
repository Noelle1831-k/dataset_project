#include "common.hpp"

using namespace std;
using namespace engine;

static bool compareCars(const Car *left, const Car *right, const string &sortMode) {
    if (sortMode == "dist") {
        if (left->dist != right->dist) return left->dist > right->dist;
        if (left->score != right->score) return left->score > right->score;
    } else if (sortMode == "energy") {
        if (left->energy != right->energy) return left->energy > right->energy;
        if (left->score != right->score) return left->score > right->score;
    } else {
        if (left->score != right->score) return left->score > right->score;
        if (left->dist != right->dist) return left->dist > right->dist;
    }
    return left->cid < right->cid;
}

vector<const Car *> engine::srchSelect(const RaceState &state, const string *team, i64 minScore) {
    vector<const Car *> picked;
    for (const auto &car : state.cars) {
        if (team != nullptr && car.team != *team) {
            continue;
        }
        if (car.score < minScore) {
            continue;
        }
        picked.push_back(&car);
    }
    return picked;
}

vector<const Car *> engine::srchRank(const RaceState &state, const string *team, i64 minScore,
                                     const string &sortMode, size_t top) {
    vector<const Car *> picked = srchSelect(state, team, minScore);
    sort(picked.begin(), picked.end(), [&](const Car *left, const Car *right) {
        return compareCars(left, right, sortMode);
    });
    if (picked.size() > top) {
        picked.resize(top);
    }
    return picked;
}

i64 engine::srchDistanceSpan(const vector<const Car *> &cars) {
    if (cars.empty()) {
        return 0;
    }
    i64 low = cars.front()->dist;
    i64 high = cars.front()->dist;
    for (const Car *car : cars) {
        low = min(low, car->dist);
        high = max(high, car->dist);
    }
    return high - low;
}
