#include "common.hpp"

using namespace std;
using namespace engine;

static const i64 LCG_MULT = 1103515245LL;
static const i64 LCG_ADD = 12345LL;
static const i64 LCG_MASK = 0x7FFFFFFFLL;

bool engine::build_config(const map<string, i64> &values, Config &config) {
    Config fresh;
    map<string, i64> merged = {{"seed", fresh.seed}, {"players", 2}, {"dice", 2}, {"sides", 6}};
    for (const auto &entry : values) {
        merged[entry.first] = entry.second;
    }
    i64 seed = merged["seed"];
    i64 players = merged["players"];
    i64 dice = merged["dice"];
    i64 sides = merged["sides"];
    if (seed < 0 || seed > 2147483647LL) {
        return false;
    }
    if (players < 1 || players > 8 || dice < 1 || dice > 6 || sides < 2 || sides > 20) {
        return false;
    }
    config.seed = seed;
    config.players = static_cast<int>(players);
    config.dice = static_cast<int>(dice);
    config.sides = static_cast<int>(sides);
    return true;
}

i64 engine::advance_seed(i64 seed) {
    return (seed * LCG_MULT + LCG_ADD) & LCG_MASK;
}

void engine::roll_values(i64 seed, int count, int sides, vector<int> &values, i64 &after) {
    values.clear();
    i64 current = seed;
    for (int index = 0; index < count; ++index) {
        current = advance_seed(current);
        values.push_back(static_cast<int>(current % sides) + 1);
    }
    after = current;
}

Roll engine::make_roll(i64 seq, int player, int player_count, const vector<int> &values,
                       i64 seed_after) {
    Roll record;
    record.seq = seq;
    record.player = player;
    record.round = (seq - 1) / player_count + 1;
    record.dice = values;
    record.seed_after = seed_after;
    for (int value : values) {
        record.total += value;
    }
    return record;
}

int engine::player_id(i64 turn, int players) {
    return static_cast<int>((turn - 1) % players) + 1;
}
