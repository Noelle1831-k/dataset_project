#include "app.hpp"

World::World() {
    turn = 0;
}

void World::reset() {
    items.clear();
    turn = 0;
}

Territory *World::get(const string &id) {
    map<string, Territory>::iterator it = items.find(id);
    if (it == items.end()) {
        return NULL;
    }
    return &it->second;
}

void World::put(const string &id, const Territory &rec) {
    items[id] = rec;
}

void World::drop(const string &id) {
    items.erase(id);
}

int World::count() const {
    return (int)items.size();
}

vector<string> World::ids() const {
    vector<string> out;
    for (map<string, Territory>::const_iterator it = items.begin(); it != items.end(); ++it) {
        out.push_back(it->first);
    }
    return out;
}

vector<string> World::owners() const {
    vector<string> out;
    for (map<string, Territory>::const_iterator it = items.begin(); it != items.end(); ++it) {
        if (out.size() == 0 || out.back() != it->second.owner) {
            bool seen = false;
            for (size_t k = 0; k < out.size(); k += 1) {
                if (out[k] == it->second.owner) {
                    seen = true;
                    break;
                }
            }
            if (!seen) {
                out.push_back(it->second.owner);
            }
        }
    }
    sort(out.begin(), out.end());
    return out;
}

map<string, Territory> World::snapshot() const {
    map<string, Territory> snap;
    for (map<string, Territory>::const_iterator it = items.begin(); it != items.end(); ++it) {
        snap[it->first] = it->second;
    }
    return snap;
}

void World::restore(const map<string, Territory> &snap) {
    items = snap;
}

Territory make_record(const string &owner, const string &terrain, int troops, int gold, int turn) {
    Territory rec;
    rec.id = "";
    rec.owner = owner;
    rec.terrain = terrain;
    rec.troops = troops;
    rec.gold = gold;
    rec.power = 0;
    rec.turn = turn;
    recompute_power(rec);
    return rec;
}

int compute_power(const Territory &rec) {
    int mul = terrain_mul(rec.terrain);
    if (mul < 0) {
        mul = 100;
    }
    return (rec.troops * mul) / 100;
}

void recompute_power(Territory &rec) {
    rec.power = compute_power(rec);
}
