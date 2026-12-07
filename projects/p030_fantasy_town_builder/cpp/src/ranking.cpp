#include "app.hpp"
#include <algorithm>
#include <cmath>
using namespace std;

namespace ranking {

bool adjacent(int left, int right) {
    int difference = abs(left - right);
    if (difference == 1) {
        return true;
    }
    return (left == 1 && right == MAX_SLOTS) ||
           (right == 1 && left == MAX_SLOTS);
}

int scoreOf(const store::Town &town, const store::Building &item) {
    const store::TypeInfo *info = store::typeInfo(item.type);
    int score = info->score + item.level * 10;
    for (const store::Building &other : town.buildings) {
        if (other.id == item.id || other.type != "park") {
            continue;
        }
        if (adjacent(item.slot, other.slot)) {
            score += 8;
        }
    }
    return score;
}

vector<RankRow> rankRows(const store::Town &town, int limit) {
    vector<RankRow> rows;
    for (const store::Building &item : town.buildings) {
        rows.push_back({item.id, scoreOf(town, item)});
    }
    sort(rows.begin(), rows.end(), [](const RankRow &left,
                                     const RankRow &right) {
        if (left.score != right.score) {
            return left.score > right.score;
        }
        return left.id < right.id;
    });
    int count = min(limit, static_cast<int>(rows.size()));
    rows.resize(count);
    return rows;
}

int bestScore(const store::Town &town) {
    vector<RankRow> rows = rankRows(town, 1);
    return rows.empty() ? 0 : rows[0].score;
}

}  // namespace ranking
