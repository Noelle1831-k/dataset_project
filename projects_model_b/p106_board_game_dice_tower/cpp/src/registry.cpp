#include "common.hpp"
using namespace std;
using namespace engine;

void Registry::reset(const Config &next) {
    config = next;
    ready = true;
    rolls.clear();
    ordered.clear();
    players.clear();
    next_player = 1;
    total_sum = 0;
}

i64 Registry::player_id(const string &name) {
    auto found = players.find(name);
    if (found == players.end()) {
        players[name] = next_player;
        next_player += 1;
        return players[name];
    }
    return found->second;
}

void Registry::add(const Roll &roll) {
    rolls[roll.roll_id] = roll;
    ordered.push_back(roll.roll_id);
    total_sum += roll.total;
}

const Roll *Registry::get(i64 roll_id) const {
    auto found = rolls.find(roll_id);
    if (found == rolls.end()) {
        return nullptr;
    }
    return &found->second;
}

size_t Registry::active_count() const {
    return ordered.size();
}

vector<Roll> Registry::all_rolls() const {
    vector<Roll> result;
    for (i64 roll_id : ordered) {
        result.push_back(rolls.at(roll_id));
    }
    return result;
}

pair<i64, i64> Registry::restore(const vector<i64> &ordered_ids,
                                 const unordered_map<string, i64> &player_map,
                                 i64 next, i64 sequence, i64 next_roll) {
    unordered_map<i64, Roll> kept;
    for (i64 roll_id : ordered_ids) {
        kept[roll_id] = rolls.at(roll_id);
    }
    ordered = ordered_ids;
    rolls = std::move(kept);
    players = player_map;
    next_player = next;
    total_sum = 0;
    for (i64 roll_id : ordered) {
        total_sum += rolls.at(roll_id).total;
    }
    return {sequence, next_roll};
}
