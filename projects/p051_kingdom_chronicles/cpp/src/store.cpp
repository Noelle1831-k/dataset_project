#include "app.hpp"

using namespace std;

Kingdom::Kingdom(const string &id, long long g, long long f,
                 long long w, long long s)
    : kid(id), gold(g), food(f), wood(w), stone(s) {
    turn = 0;
    territory = 1;
    farms = 0;
    mines = 0;
    lumberyards = 0;
    barracks = 0;
    walls = 0;
    infantry = 0;
    archer = 0;
    cavalry = 0;
    agriculture = 0;
    metallurgy = 0;
    logistics = 0;
}

long long Kingdom::army() const {
    return infantry + archer + cavalry;
}

long long Kingdom::buildings() const {
    return farms + mines + lumberyards + barracks + walls;
}

long long Kingdom::techs() const {
    return agriculture + metallurgy + logistics;
}

long long Kingdom::army_cap() const {
    return 20 + 10 * barracks + 5 * walls + 5 * logistics;
}

long long Kingdom::building_count(const string &name) const {
    if (name == "farm") {
        return farms;
    }
    if (name == "mine") {
        return mines;
    }
    if (name == "lumberyard") {
        return lumberyards;
    }
    if (name == "barracks") {
        return barracks;
    }
    if (name == "wall") {
        return walls;
    }
    return 0;
}

void Kingdom::add_building(const string &name, long long qty) {
    if (name == "farm") {
        farms += qty;
    } else if (name == "mine") {
        mines += qty;
    } else if (name == "lumberyard") {
        lumberyards += qty;
    } else if (name == "barracks") {
        barracks += qty;
    } else if (name == "wall") {
        walls += qty;
    }
}

long long Kingdom::unit_count(const string &name) const {
    if (name == "infantry") {
        return infantry;
    }
    if (name == "archer") {
        return archer;
    }
    if (name == "cavalry") {
        return cavalry;
    }
    return 0;
}

void Kingdom::add_units(const string &name, long long qty) {
    if (name == "infantry") {
        infantry += qty;
    } else if (name == "archer") {
        archer += qty;
    } else if (name == "cavalry") {
        cavalry += qty;
    }
}

long long Kingdom::remove_units(const string &name, long long qty) {
    if (qty <= 0) {
        return 0;
    }
    long long take = qty;
    long long have = unit_count(name);
    if (take > have) {
        take = have;
    }
    if (name == "infantry") {
        infantry -= take;
    } else if (name == "archer") {
        archer -= take;
    } else if (name == "cavalry") {
        cavalry -= take;
    }
    return take;
}

Kingdom *Store::find(const string &kid) {
    for (size_t i = 0; i < realms.size(); ++i) {
        if (realms[i].kid == kid) {
            return &realms[i];
        }
    }
    return NULL;
}

bool Store::has(const string &kid) const {
    for (size_t i = 0; i < realms.size(); ++i) {
        if (realms[i].kid == kid) {
            return true;
        }
    }
    return false;
}

long long Store::count() const {
    return (long long)realms.size();
}

bool Store::add(const Kingdom &realm) {
    if (has(realm.kid)) {
        return false;
    }
    realms.push_back(realm);
    return true;
}

Snapshot Store::snapshot() const {
    Snapshot snap;
    snap.realms = realms;
    return snap;
}

void Store::restore(const Snapshot &snap) {
    realms = snap.realms;
}
