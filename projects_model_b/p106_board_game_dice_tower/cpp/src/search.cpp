#include "common.hpp"
using namespace std;
using namespace engine;

bool engine::srch_contains_face(const Roll &roll, i64 face) {
    i64 index = 0;
    while (index < static_cast<i64>(roll.values.size())) {
        if (roll.values[index] == face) {
            return true;
        }
        index += 1;
    }
    return false;
}

bool engine::srch_accepts(const Roll &roll, const string *player, i64 minimum,
                          i64 maximum, const i64 *face) {
    if (player != nullptr && roll.player != *player) {
        return false;
    }
    if (roll.total < minimum || roll.total > maximum) {
        return false;
    }
    if (face != nullptr && !srch_contains_face(roll, *face)) {
        return false;
    }
    return true;
}

vector<Roll> engine::srch_filter(const vector<Roll> &rolls, const string *player,
                                 i64 minimum, i64 maximum, const i64 *face) {
    vector<Roll> chosen;
    for (const Roll &roll : rolls) {
        if (srch_accepts(roll, player, minimum, maximum, face)) {
            chosen.push_back(roll);
        }
    }
    sort(chosen.begin(), chosen.end(), [](const Roll &left, const Roll &right) {
        return left.roll_id < right.roll_id;
    });
    return chosen;
}

vector<Roll> engine::srch_rank(const vector<Roll> &rolls, i64 top) {
    vector<Roll> ranked = rolls;
    sort(ranked.begin(), ranked.end(), [](const Roll &left, const Roll &right) {
        if (left.total != right.total) {
            return left.total > right.total;
        }
        if (left.best != right.best) {
            return left.best > right.best;
        }
        return left.roll_id < right.roll_id;
    });
    if (top < static_cast<i64>(ranked.size())) {
        ranked.resize(static_cast<size_t>(top));
    }
    return ranked;
}
