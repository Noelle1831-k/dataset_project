#include "common.hpp"

namespace engine {

using namespace std;

vector<Unit> filterUnits(const vector<Unit> &units, const string *side, int zone,
                         const string *uid) {
    vector<Unit> kept;
    for (const Unit &unit : units) {
        if (!unit.active) {
            continue;
        }
        if (side != nullptr && unit.side != *side) {
            continue;
        }
        if (zone != 0 && unit.zone != zone) {
            continue;
        }
        if (uid != nullptr && unit.uid != *uid) {
            continue;
        }
        kept.push_back(unit);
    }
    return kept;
}

bool unitBefore(const Unit &left, const Unit &right) {
    if (left.strength != right.strength) {
        return left.strength > right.strength;
    }
    if (left.morale != right.morale) {
        return left.morale > right.morale;
    }
    return left.seq < right.seq;
}

void sortUnits(vector<Unit> &units) {
    stable_sort(units.begin(), units.end(), unitBefore);
}

vector<Unit> topK(const vector<Unit> &units, int limit) {
    if (limit <= 0) {
        return units;
    }
    if (static_cast<int>(units.size()) <= limit) {
        return units;
    }
    return vector<Unit>(units.begin(), units.begin() + limit);
}

const Unit *strongest(const vector<Unit> &units) {
    const Unit *best = nullptr;
    for (const Unit &unit : units) {
        if (!unit.active) {
            continue;
        }
        if (best == nullptr || unitBefore(unit, *best)) {
            best = &unit;
        }
    }
    return best;
}

}  // namespace engine
