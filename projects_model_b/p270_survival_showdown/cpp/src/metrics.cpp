#include "common.hpp"

using namespace std;

namespace engine {

i64 met_mean(const vector<int> &values) {
    if (values.empty()) {
        return 0;
    }
    i64 total = 0;
    for (int value : values) {
        total += value;
    }
    return total / static_cast<i64>(values.size());
}

int met_median(const vector<int> &sorted_values) {
    if (sorted_values.empty()) {
        return 0;
    }
    return sorted_values[sorted_values.size() / 2];
}

int met_percentile(const vector<int> &sorted_values, int percent) {
    if (sorted_values.empty()) {
        return 0;
    }
    size_t index = (sorted_values.size() - 1) * static_cast<size_t>(percent) / 100;
    return sorted_values[index];
}

string met_state(const Player &player, i64 score, int kills, int wave,
                 int tick, const Registry &registry) {
    ostringstream out;
    out << "STATE state=" << (player.alive() ? "alive" : "dead")
        << " hp=" << player.hp << " ammo=" << player.ammo
        << " armor=" << player.armor << " sector=" << player.sector
        << " wave=" << wave << " score=" << score << " kills=" << kills
        << " tick=" << tick << " alive=" << registry.active_count()
        << " total=" << registry.total();
    return out.str();
}

string met_summary(const Player &player, const Registry &registry,
                   i64 score, int kills, int tick) {
    vector<Enemy> enemies = registry.all();
    vector<int> threats;
    vector<Enemy> active;
    for (const Enemy &enemy : enemies) {
        threats.push_back(enemy.threat);
        if (enemy.active) {
            active.push_back(enemy);
        }
    }
    sort(threats.begin(), threats.end());
    string top_id = "none";
    if (!active.empty()) {
        size_t best = 0;
        for (size_t index = 1; index < active.size(); ++index) {
            if (active[index].threat > active[best].threat ||
                (active[index].threat == active[best].threat &&
                 active[index].ident < active[best].ident)) {
                best = index;
            }
        }
        top_id = active[best].ident;
    }
    ostringstream out;
    out << "SUMMARY state=" << (player.alive() ? "alive" : "dead")
        << " hp=" << player.hp << " ammo=" << player.ammo
        << " armor=" << player.armor << " sector=" << player.sector
        << " wave=" << dom_current_wave(player, kills) << " score=" << score
        << " kills=" << kills << " tick=" << tick
        << " alive=" << registry.active_count()
        << " down=" << registry.down_count()
        << " total=" << registry.total()
        << " avg_threat=" << met_mean(threats)
        << " median_threat=" << met_median(threats)
        << " p90_threat=" << met_percentile(threats, 90)
        << " top_id=" << top_id;
    return out.str();
}

string met_filter_header(int matches, int returned, int total) {
    ostringstream out;
    out << "FILTER matches=" << matches << " returned=" << returned
        << " total=" << total;
    return out.str();
}

string met_enemy(const Enemy &enemy) {
    ostringstream out;
    out << "ENEMY id=" << enemy.ident << " kind=" << enemy.kind
        << " hp=" << enemy.hp << " max_hp=" << enemy.max_hp
        << " threat=" << enemy.threat << " sector=" << enemy.sector
        << " state=" << enemy.state_word();
    return out.str();
}

}  // namespace engine
