#include "app.hpp"

using namespace std;

int total_hp(const vector<Enemy> &items) {
    int total = 0;
    for (size_t index = 0; index < items.size(); index += 1) {
        total += items[index].hp;
    }
    return total;
}

int mean_hp(const vector<Enemy> &items) {
    if (items.empty()) {
        return 0;
    }
    return total_hp(items) / static_cast<int>(items.size());
}

int median_hp(const vector<Enemy> &items) {
    if (items.empty()) {
        return 0;
    }
    vector<int> values;
    for (size_t index = 0; index < items.size(); index += 1) {
        values.push_back(items[index].hp);
    }
    sort(values.begin(), values.end());
    size_t pos = (values.size() - 1) / 2;
    return values[pos];
}

string cmd_stats(GameState &state, const vector<string> &args) {
    guard_init(state);
    if (!args.empty()) {
        throw CmdError("ARGS");
    }
    const vector<Enemy> &items = state.enemies;
    int total_bounty = 0;
    for (size_t index = 0; index < items.size(); index += 1) {
        total_bounty += items[index].bounty;
    }
    int alive = state.alive ? 1 : 0;
    return "STATS tick=" + to_string(state.tick) + " arena=" + to_string(state.arena) +
           " enemies=" + to_string(enemy_count(state)) + " alive=" + to_string(alive) +
           " hp=" + to_string(state.hp) + " ammo=" + to_string(state.ammo) +
           " score=" + to_string(state.score) + " kills=" + to_string(state.kills) +
           " best_combo=" + to_string(state.best_combo) + " total_hp=" + to_string(total_hp(items)) +
           " total_bounty=" + to_string(total_bounty) + " mean_hp=" + to_string(mean_hp(items)) +
           " median_hp=" + to_string(median_hp(items)) + " top_bounty=" + to_string(top_bounty(items)) +
           " top=" + top_ids(items, 3);
}
