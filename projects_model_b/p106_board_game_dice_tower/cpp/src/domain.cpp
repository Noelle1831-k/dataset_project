#include "common.hpp"
using namespace std;
using namespace engine;

Config engine::dom_make_config(const string &tower, i64 dice, i64 sides, i64 seed) {
    Config config;
    config.tower = tower;
    config.dice = dice;
    config.sides = sides;
    config.seed = seed;
    return config;
}

i64 derive_die(const Config &config, i64 sequence, i64 player_id, i64 die_index) {
    i64 raw = config.seed * 131 + sequence * 97 + player_id * 53;
    raw += die_index * 29 + static_cast<i64>(config.tower.size()) * 17;
    raw += config.sides * 7;
    return raw % config.sides + 1;
}

Roll engine::dom_build_roll(const Config &config, i64 roll_id,
                            const string &player, i64 player_id, i64 sequence) {
    Roll roll;
    roll.roll_id = roll_id;
    roll.player = player;
    roll.player_id = player_id;
    i64 index = 0;
    while (index < config.dice) {
        roll.values.push_back(derive_die(config, sequence, player_id, index));
        index += 1;
    }
    roll.perfect = true;
    for (i64 value : roll.values) {
        roll.total += value;
        if (value > roll.best) {
            roll.best = value;
        }
        if (value != config.sides) {
            roll.perfect = false;
        }
    }
    return roll;
}

string engine::dom_csv(const Roll &roll) {
    string csv;
    for (size_t index = 0; index < roll.values.size(); ++index) {
        if (index > 0) {
            csv += ",";
        }
        csv += to_string(roll.values[index]);
    }
    return csv;
}

bool engine::dom_valid_face(i64 face, i64 sides) {
    return face >= 1 && face <= sides;
}
