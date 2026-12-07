#include "common.hpp"

using namespace std;
using namespace engine;

vector<i64> engine::numericValues(const Race &race) {
    vector<string> ids;
    ids.reserve(race.entrants.size());
    for (const auto &pair : race.entrants) {
        ids.push_back(pair.first);
    }
    sort(ids.begin(), ids.end());
    vector<i64> values;
    values.reserve(ids.size());
    for (const string &carId : ids) {
        values.push_back(race.entrants.at(carId).speed);
    }
    return values;
}

i64 engine::meanOf(const vector<i64> &values) {
    i64 total = 0;
    for (i64 value : values) {
        total += value;
    }
    if (values.empty()) {
        return 0;
    }
    return total / static_cast<i64>(values.size());
}

i64 engine::upperMedian(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    return ordered[ordered.size() / 2];
}

vector<string> engine::renderStats(const Race *race) {
    if (race == nullptr) {
        return errLine(ErrCode::NotFound);
    }
    if (race->entrants.empty()) {
        return errLine(ErrCode::Empty);
    }
    vector<i64> values = numericValues(*race);
    i64 low = values[0];
    i64 high = values[0];
    i64 totalDist = 0;
    const Entrant *leader = nullptr;
    for (const auto &pair : race->entrants) {
        const Entrant &row = pair.second;
        i64 value = row.speed;
        if (value < low) {
            low = value;
        } else if (value > high) {
            high = value;
        }
        totalDist += row.dist;
        if (leader == nullptr || row.dist > leader->dist ||
            (row.dist == leader->dist && row.speed > leader->speed) ||
            (row.dist == leader->dist && row.speed == leader->speed && row.id < leader->id)) {
            leader = &row;
        }
    }
    string leaderId = leader == nullptr ? "-" : leader->id;
    return {"STATS " + race->id + " ticks=" + to_string(race->tick) + " cars=" +
            to_string(race->entrants.size()) + " mean=" + to_string(meanOf(values)) +
            " median=" + to_string(upperMedian(values)) + " min=" + to_string(low) +
            " max=" + to_string(high) + " leader=" + leaderId + " dist=" + to_string(totalDist)};
}
