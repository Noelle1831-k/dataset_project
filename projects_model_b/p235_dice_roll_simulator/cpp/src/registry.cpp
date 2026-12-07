#include "common.hpp"

using namespace std;

namespace engine {

Roll Registry::insert(const vector<i64> &values) {
    Roll roll = buildRoll(nextId, values);
    rolls[roll.id] = roll;
    order.push_back(roll.id);
    nextId += 1;
    return roll;
}

const Roll *Registry::get(i64 id) const {
    map<i64, Roll>::const_iterator found = rolls.find(id);
    if (found == rolls.end()) {
        return nullptr;
    }
    return &found->second;
}

bool Registry::remove(i64 id) {
    map<i64, Roll>::iterator found = rolls.find(id);
    if (found == rolls.end()) {
        return false;
    }
    rolls.erase(found);
    vector<i64>::iterator position = find(order.begin(), order.end(), id);
    if (position != order.end()) {
        order.erase(position);
    }
    return true;
}

i64 Registry::size() const {
    return static_cast<i64>(order.size());
}

const Roll *Registry::last() const {
    if (order.empty()) {
        return nullptr;
    }
    return get(order.back());
}

vector<Roll> Registry::all() const {
    vector<Roll> records;
    for (size_t i = 0; i < order.size(); ++i) {
        const Roll *record = get(order[i]);
        if (record != nullptr) {
            records.push_back(*record);
        }
    }
    return records;
}

vector<i64> Registry::sums() const {
    vector<i64> values;
    for (size_t i = 0; i < order.size(); ++i) {
        const Roll *record = get(order[i]);
        if (record != nullptr) {
            values.push_back(record->sum);
        }
    }
    return values;
}

pair<i64, i64> Registry::totals() const {
    i64 count = 0;
    i64 scoreTotal = 0;
    for (size_t i = 0; i < order.size(); ++i) {
        const Roll *record = get(order[i]);
        if (record != nullptr) {
            count += 1;
            scoreTotal += record->score;
        }
    }
    return make_pair(count, scoreTotal);
}

}
