#include "common.hpp"

namespace engine {
using namespace std;

vector<Unit> filterByRole(const vector<Unit> &units, const string &role,
                          bool useRole) {
    vector<Unit> selected;
    for (const Unit &unit : units) {
        if (!useRole || unit.role == role) {
            selected.push_back(unit);
        }
    }
    return selected;
}

bool rankLess(const Unit &left, const Unit &right) {
    i64 leftScore = scoreUnit(left);
    i64 rightScore = scoreUnit(right);
    if (leftScore != rightScore) {
        return leftScore > rightScore;
    }
    if (left.atk != right.atk) {
        return left.atk > right.atk;
    }
    return left.eid < right.eid;
}

vector<Unit> topUnits(vector<Unit> units, i64 limit) {
    if (limit <= 0) {
        return {};
    }
    sort(units.begin(), units.end(), rankLess);
    i64 keep = min<i64>(limit, static_cast<i64>(units.size()));
    units.resize(static_cast<size_t>(keep));
    return units;
}
}  // namespace engine
