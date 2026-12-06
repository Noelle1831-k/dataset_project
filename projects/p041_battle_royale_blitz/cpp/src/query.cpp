#include "app.hpp"

using namespace std;

vector<Player> alive_players_copy(Arena *a) {
    vector<Player> out;
    if (a == NULL) {
        return out;
    }
    for (map<string, Player>::iterator it = a->players.begin(); it != a->players.end(); ++it) {
        if (it->second.hp > 0) {
            out.push_back(it->second);
        }
    }
    return out;
}

vector<Player> scan_players(Arena *a, const string &squad, int min_hp,
    int max_hp, int weapon_min) {
    vector<Player> out;
    if (a == NULL) {
        return out;
    }
    for (map<string, Player>::iterator it = a->players.begin(); it != a->players.end(); ++it) {
        const Player &p = it->second;
        if (p.hp < 1) {
            continue;
        }
        if (min_hp > -1000000 && p.hp < min_hp) {
            continue;
        }
        if (max_hp < 1000000 && p.hp > max_hp) {
            continue;
        }
        if (weapon_min > -1 && p.weapon < weapon_min) {
            continue;
        }
        if (!squad.empty() && p.squad != squad) {
            continue;
        }
        out.push_back(p);
    }
    return out;
}

int distinct_squads(const vector<Player> &players) {
    map<string, int> seen;
    int total = 0;
    for (size_t i = 0; i < players.size(); ++i) {
        const string &name = players[i].squad;
        if (seen.find(name) == seen.end()) {
            seen[name] = 1;
            total += 1;
        }
    }
    return total;
}

int max_weapon(const vector<Player> &players) {
    int best = -1;
    for (size_t i = 0; i < players.size(); ++i) {
        if (players[i].weapon > best) {
            best = players[i].weapon;
        }
    }
    return best;
}
