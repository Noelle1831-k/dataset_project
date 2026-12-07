#include "app.hpp"

#include <map>
#include <utility>

static const std::map<std::string, std::pair<int, int> > &weaponTable() {
    static const std::map<std::string, std::pair<int, int> > table = {
        {"PISTOL", std::make_pair(2, 10)},
        {"RIFLE", std::make_pair(3, 20)},
        {"SHOTGUN", std::make_pair(1, 35)},
        {"SNIPER", std::make_pair(6, 40)},
    };
    return table;
}

bool isWeaponName(const std::string &name) {
    return weaponTable().find(name) != weaponTable().end();
}

int weaponRange(const std::string &name) {
    std::map<std::string, std::pair<int, int> >::const_iterator it = weaponTable().find(name);
    if (it == weaponTable().end()) {
        return 0;
    }
    return it->second.first;
}

int weaponDamage(const std::string &name) {
    std::map<std::string, std::pair<int, int> >::const_iterator it = weaponTable().find(name);
    if (it == weaponTable().end()) {
        return 0;
    }
    return it->second.second;
}

int manhattan(int x1, int y1, int x2, int y2) {
    int dx = x1 - x2;
    int dy = y1 - y2;
    if (dx < 0) {
        dx = -dx;
    }
    if (dy < 0) {
        dy = -dy;
    }
    return dx + dy;
}

Arena::Arena()
    : ready(false), width(0), height(0), tick(0), moves(0), attacks(0),
      pickups(0), damage(0), kills(0), fighters() {
}

void Arena::reset(int w, int h) {
    ready = true;
    width = w;
    height = h;
    tick = 0;
    moves = 0;
    attacks = 0;
    pickups = 0;
    damage = 0;
    kills = 0;
    fighters.clear();
}

Fighter *Arena::find(const std::string &fid) {
    for (std::size_t i = 0; i < fighters.size(); i += 1) {
        if (fighters[i].id == fid) {
            return &fighters[i];
        }
    }
    return nullptr;
}

int Arena::aliveCount() const {
    int count = 0;
    for (std::size_t i = 0; i < fighters.size(); i += 1) {
        if (fighters[i].alive) {
            count += 1;
        }
    }
    return count;
}

int Arena::sumHp() const {
    int total = 0;
    for (std::size_t i = 0; i < fighters.size(); i += 1) {
        if (fighters[i].alive) {
            total += fighters[i].hp;
        }
    }
    return total;
}

int Arena::sumArmor() const {
    int total = 0;
    for (std::size_t i = 0; i < fighters.size(); i += 1) {
        if (fighters[i].alive) {
            total += fighters[i].armor;
        }
    }
    return total;
}

std::vector<const Fighter *> Arena::living() const {
    std::vector<const Fighter *> out;
    for (std::size_t i = 0; i < fighters.size(); i += 1) {
        if (fighters[i].alive) {
            out.push_back(&fighters[i]);
        }
    }
    return out;
}

Fighter &Arena::add(const std::string &fid, int x, int y) {
    Fighter fighter;
    fighter.id = fid;
    fighter.x = x;
    fighter.y = y;
    fighter.hp = START_HP;
    fighter.armor = 0;
    fighter.kills = 0;
    fighter.alive = true;
    fighter.weapon = "PISTOL";
    fighters.push_back(fighter);
    return fighters.back();
}

Snapshot Arena::snapshot() const {
    Snapshot snap;
    snap.width = width;
    snap.height = height;
    snap.tick = tick;
    snap.moves = moves;
    snap.attacks = attacks;
    snap.pickups = pickups;
    snap.damage = damage;
    snap.kills = kills;
    snap.fighters = fighters;
    return snap;
}

void Arena::restore(const Snapshot &snap) {
    width = snap.width;
    height = snap.height;
    tick = snap.tick;
    moves = snap.moves;
    attacks = snap.attacks;
    pickups = snap.pickups;
    damage = snap.damage;
    kills = snap.kills;
    fighters = snap.fighters;
}

History::History() : stack() {
}

void History::clear() {
    stack.clear();
}

void History::push(const Arena &arena) {
    if (static_cast<int>(stack.size()) >= HISTORY_LIMIT) {
        stack.erase(stack.begin());
    }
    stack.push_back(arena.snapshot());
}

int History::depth() const {
    return static_cast<int>(stack.size());
}

bool History::undo(Arena &arena, int n) {
    if (n < 1 || n > MAX_UNDO || static_cast<int>(stack.size()) < n) {
        return false;
    }
    int step = 0;
    while (step < n) {
        Snapshot snap = stack.back();
        stack.pop_back();
        arena.restore(snap);
        step += 1;
    }
    return true;
}
