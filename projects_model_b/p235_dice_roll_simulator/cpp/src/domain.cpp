#include "common.hpp"
#include <set>

using namespace std;

namespace engine {

string statusError(Status status) {
    switch (status) {
        case Status::BadArg: return "ERR ARG";
        case Status::BadSyntax: return "ERR SYNTAX";
        case Status::Range: return "ERR RANGE";
        case Status::State: return "ERR STATE";
        case Status::NotFound: return "ERR NOT_FOUND";
        case Status::Empty: return "ERR EMPTY";
        default: return "";
    }
}

Step advance(i64 state, i64 sides) {
    const i64 next = (state * 48271) % 2147483647;
    return Step{next, (next % sides) + 1};
}

bool isUniform(const vector<i64> &values) {
    if (values.size() < 2) {
        return false;
    }
    const i64 first = values[0];
    for (size_t i = 0; i < values.size(); ++i) {
        if (values[i] != first) {
            return false;
        }
    }
    return true;
}

bool isStraight(const vector<i64> &values) {
    if (values.size() < 3) {
        return false;
    }
    vector<i64> uniq = values;
    sort(uniq.begin(), uniq.end());
    for (size_t i = 1; i < uniq.size(); ++i) {
        if (uniq[i] == uniq[i - 1]) {
            return false;
        }
        if (uniq[i] != uniq[i - 1] + 1) {
            return false;
        }
    }
    return true;
}

i64 scoreOf(const vector<i64> &values) {
    i64 total = 0;
    for (size_t i = 0; i < values.size(); ++i) {
        total += values[i];
    }
    i64 result = total * 100;
    if (isUniform(values)) {
        result += 500;
    }
    if (isStraight(values)) {
        result += 300;
    }
    map<i64, i64> counts;
    i64 peak = 0;
    for (size_t i = 0; i < values.size(); ++i) {
        counts[values[i]] += 1;
        peak = max(peak, counts[values[i]]);
    }
    if (peak >= 3) {
        result += 200;
    }
    return result;
}

Roll buildRoll(i64 id, const vector<i64> &values) {
    Roll roll;
    roll.id = id;
    roll.dice = values;
    for (size_t i = 0; i < values.size(); ++i) {
        roll.sum += values[i];
        if (i == 0 || values[i] < roll.minv) {
            roll.minv = values[i];
        }
        if (i == 0 || values[i] > roll.maxv) {
            roll.maxv = values[i];
        }
    }
    set<i64> seen(values.begin(), values.end());
    roll.distinct = static_cast<i64>(seen.size());
    roll.straight = isStraight(values) ? 1 : 0;
    roll.uniform = isUniform(values) ? 1 : 0;
    roll.score = scoreOf(values);
    return roll;
}

}
