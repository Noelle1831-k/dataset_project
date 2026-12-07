#include "app.hpp"

using namespace std;

int median_of(vector<int> values) {
    if (values.empty()) {
        return 0;
    }
    sort(values.begin(), values.end());
    size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

vector<string> run_stats(Game &game) {
    if (!game.inited) {
        return {"ERR NO_INIT"};
    }
    vector<Entity *> monsters = sorted_entities(game, 'M', true);
    int treasures = count_alive(game, 'T');
    int total_hp = 0;
    int total_atk = 0;
    long long threat_total = 0;
    long long maximum_threat = 0;
    vector<int> hps;
    for (size_t i = 0; i < monsters.size(); i += 1) {
        Entity *monster = monsters[i];
        total_hp += monster->hp;
        total_atk += monster->atk;
        long long score = threat_score(*monster);
        threat_total += score;
        if (score > maximum_threat) {
            maximum_threat = score;
        }
        hps.push_back(monster->hp);
    }
    int average_hp = 0;
    if (!monsters.empty()) {
        average_hp = total_hp / static_cast<int>(monsters.size());
    }
    string state_line = "STATE turn=" + to_string(game.turns) +
        " hero_hp=" + to_string(game.hero_hp) +
        " hero_max=" + to_string(game.hero_max) +
        " atk=" + to_string(game.hero_atk) +
        " px=" + to_string(game.pos_x) +
        " py=" + to_string(game.pos_y) +
        " gold=" + to_string(game.gold) +
        " kills=" + to_string(game.kills);
    string stats_line = "STATS monsters=" + to_string(monsters.size()) +
        " treasures=" + to_string(treasures) +
        " total_hp=" + to_string(total_hp) +
        " total_atk=" + to_string(total_atk) +
        " threat=" + to_string(threat_total) +
        " avg_hp=" + to_string(average_hp) +
        " median_hp=" + to_string(median_of(hps)) +
        " max_threat=" + to_string(maximum_threat);
    return {state_line, stats_line, "END STATS"};
}
