#include "app.hpp"

using namespace std;

Player make_player(const string &id, int x, int y, int hp, const string &squad) {
    Player p;
    p.id = id;
    p.x = x;
    p.y = y;
    p.hp = hp;
    p.kills = 0;
    p.weapon = 0;
    p.vest = 0;
    p.squad = squad;
    return p;
}

Arena make_arena(int n) {
    Arena a;
    a.n = n;
    a.zw = n;
    a.zh = n;
    a.kills = 0;
    a.turns = 0;
    return a;
}

bool in_bounds(const Arena &a, int x, int y) {
    if (x < 0 || y < 0) {
        return false;
    }
    if (x >= a.n || y >= a.n) {
        return false;
    }
    return true;
}

bool in_zone(const Arena &a, int x, int y) {
    if (x < 0 || y < 0) {
        return false;
    }
    if (x >= a.zw || y >= a.zh) {
        return false;
    }
    return true;
}

int clamp_int(int v, int lo, int hi) {
    if (v < lo) {
        return lo;
    }
    if (v > hi) {
        return hi;
    }
    return v;
}

bool has_player(const Arena &a, const string &id) {
    return a.players.find(id) != a.players.end();
}

Player *get_player(Arena &a, const string &id) {
    map<string, Player>::iterator it = a.players.find(id);
    if (it == a.players.end()) {
        return NULL;
    }
    return &it->second;
}

int count_alive(const Arena &a) {
    int total = 0;
    for (map<string, Player>::const_iterator it = a.players.begin(); it != a.players.end(); ++it) {
        if (it->second.hp > 0) {
            total += 1;
        }
    }
    return total;
}

bool remove_player(Arena &a, const string &id) {
    map<string, Player>::iterator it = a.players.find(id);
    if (it == a.players.end()) {
        return false;
    }
    a.players.erase(it);
    return true;
}

int chebyshev(const Player &p, const Player &q) {
    int dx = p.x - q.x;
    int dy = p.y - q.y;
    if (dx < 0) {
        dx = -dx;
    }
    if (dy < 0) {
        dy = -dy;
    }
    if (dx > dy) {
        return dx;
    }
    return dy;
}

int zone_damage(Arena &a, int dmg) {
    vector<string> doomed;
    for (map<string, Player>::iterator it = a.players.begin(); it != a.players.end(); ++it) {
        Player &p = it->second;
        if (!in_zone(a, p.x, p.y)) {
            p.hp -= dmg;
            if (p.hp < 0) {
                p.hp = 0;
            }
            if (p.hp == 0) {
                doomed.push_back(p.id);
            }
        }
    }
    int n = 0;
    for (size_t i = 0; i < doomed.size(); ++i) {
        if (remove_player(a, doomed[i])) {
            n += 1;
        }
    }
    return n;
}
