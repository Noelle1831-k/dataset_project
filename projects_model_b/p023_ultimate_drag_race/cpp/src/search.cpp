#include "common.hpp"

using namespace std;
using namespace engine;

vector<Racer> engine::filterRanked(const vector<Racer>& racers, bool hasMinTop, i64 minTop) {
    vector<Racer> picked;
    for (const Racer& racer : racers) {
        if (racer.best < 0) {
            continue;
        }
        if (hasMinTop && racer.top < minTop) {
            continue;
        }
        picked.push_back(racer);
    }
    return picked;
}

bool engine::compareRank(const Racer& left, const Racer& right) {
    if (left.best != right.best) {
        return left.best < right.best;
    }
    if (left.bestScore != right.bestScore) {
        return left.bestScore > right.bestScore;
    }
    return left.ident < right.ident;
}

vector<Racer> engine::rankRacers(const vector<Racer>& racers, i64 limit, bool hasMinTop, i64 minTop) {
    vector<Racer> picked = filterRanked(racers, hasMinTop, minTop);
    if (limit <= 0) {
        return vector<Racer>();
    }
    sort(picked.begin(), picked.end(), compareRank);
    if (static_cast<i64>(picked.size()) > limit) {
        picked.resize(static_cast<size_t>(limit));
    }
    return picked;
}
