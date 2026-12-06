#include "app.hpp"

using namespace std;

int hp_total(const vector<Player> &players) {
    int total = 0;
    for (size_t i = 0; i < players.size(); ++i) {
        total += players[i].hp;
    }
    return total;
}

int hp_mean(const vector<Player> &players) {
    if (players.empty()) {
        return 0;
    }
    return hp_total(players) / static_cast<int>(players.size());
}

int kills_total(const vector<Player> &players) {
    int total = 0;
    for (size_t i = 0; i < players.size(); ++i) {
        total += players[i].kills;
    }
    return total;
}

int zone_occupancy(const Arena &a, const vector<Player> &players) {
    int inside = 0;
    for (size_t i = 0; i < players.size(); ++i) {
        const Player &p = players[i];
        if (p.x < a.zw && p.y < a.zh) {
            inside += 1;
        }
    }
    return inside;
}

vector<string> stats_report(Arena *a) {
    vector<string> lines;
    vector<Player> players = alive_players_copy(a);
    int alive_count = static_cast<int>(players.size());
    int total = hp_total(players);
    int mean = hp_mean(players);
    int kills = kills_total(players);
    int squads = distinct_squads(players);
    int best = max_weapon(players);
    int inside = zone_occupancy(*a, players);
    lines.push_back("STATS alive " + to_string(alive_count));
    lines.push_back("STATS hp_total " + to_string(total));
    lines.push_back("STATS hp_mean " + to_string(mean));
    lines.push_back("STATS kills_total " + to_string(kills));
    lines.push_back("STATS squads " + to_string(squads));
    lines.push_back("STATS best_weapon " + to_string(best));
    lines.push_back("STATS in_zone " + to_string(inside));
    lines.push_back("OK STATS " + to_string(alive_count));
    return lines;
}
