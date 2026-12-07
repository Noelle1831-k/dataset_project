#include "app.hpp"

namespace {
const char *CHAR_NAMES[4] = {"RUNNER", "SNIPER", "TANK", "SCOUT"};
const int CHAR_STATS[4][4] = {
    {80, 120, 6, 2},
    {70, 90, 12, 1},
    {140, 70, 5, 5},
    {60, 110, 7, 3},
};
}

bool lookupChar(const std::string &name, int *stats) {
    for (int i = 0; i < 4; ++i) {
        if (name == CHAR_NAMES[i]) {
            for (int k = 0; k < 4; ++k) {
                stats[k] = CHAR_STATS[i][k];
            }
            return true;
        }
    }
    return false;
}

Survivor::Survivor(const std::string &id, const std::string &kind, int place) {
    int stats[4] = {0, 0, 0, 0};
    lookupChar(kind, stats);
    sid = id;
    charName = kind;
    zone = place;
    hp = stats[0];
    maxHp = stats[0];
    stam = stats[1];
    maxStam = stats[1];
    atk = stats[2];
    deff = stats[3];
    supply = 0;
    score = 0;
    alive = true;
}

std::string Survivor::status() const {
    return alive ? "ALIVE" : "DOWN";
}

int Survivor::takeDamage(int amount) {
    if (amount <= 0 || !alive) {
        return 0;
    }
    hp -= amount;
    if (hp <= 0) {
        hp = 0;
        alive = false;
    }
    return amount;
}

void Survivor::heal(int amount) {
    if (amount <= 0) {
        return;
    }
    hp = std::min(maxHp, hp + amount);
}

void Survivor::spend(int amount) {
    if (stam < amount) {
        throw AppError{"STAM"};
    }
    stam -= amount;
}

void Survivor::regen(int amount) {
    stam = std::min(maxStam, stam + amount);
}

World::World() {
    tick = 0;
    escaped = 0;
    for (int z = 0; z < 24; ++z) {
        threat.push_back((z * 3) % 7 + 2);
    }
}

int World::aliveCount() const {
    int total = 0;
    for (std::size_t i = 0; i < survivors.size(); ++i) {
        if (survivors[i].alive) {
            total += 1;
        }
    }
    return total;
}

Survivor *World::create(const std::string &sid, const std::string &kind, int place) {
    if (index.find(sid) != index.end()) {
        throw AppError{"DUP"};
    }
    if (survivors.size() >= 64) {
        throw AppError{"CAP"};
    }
    survivors.push_back(Survivor(sid, kind, place));
    index[sid] = static_cast<int>(survivors.size()) - 1;
    return &survivors.back();
}

Survivor *World::find(const std::string &sid) {
    std::map<std::string, int>::iterator it = index.find(sid);
    if (it == index.end()) {
        throw AppError{"NOID"};
    }
    return &survivors[static_cast<std::size_t>(it->second)];
}

Survivor World::remove(const std::string &sid) {
    std::map<std::string, int>::iterator it = index.find(sid);
    if (it == index.end()) {
        throw AppError{"NOID"};
    }
    int pos = it->second;
    Survivor removed = survivors[static_cast<std::size_t>(pos)];
    survivors.erase(survivors.begin() + pos);
    index.clear();
    for (std::size_t i = 0; i < survivors.size(); ++i) {
        index[survivors[i].sid] = static_cast<int>(i);
    }
    return removed;
}

int scoreTotal(const World &world) {
    int total = 0;
    for (std::size_t i = 0; i < world.survivors.size(); ++i) {
        total += world.survivors[i].score;
    }
    return total;
}
