#include "app.hpp"

namespace {

const char *const TERRAIN_NAMES[5] = {"PLAIN", "FOREST", "HILL", "SWAMP", "MOUNTAIN"};
const ll TERRAIN_TABLE[5][5] = {
    {10000, 10000, 10000, 10000, 10000},
    {8000, 6000, 15000, 12000, 9000},
    {7000, 13000, 8000, 14000, 10000},
    {6000, 5000, 7000, 9000, 7000},
    {5000, 16000, 6000, 16000, 8000},
};

int terrain_index(const std::string &name) {
    for (int index = 0; index < 5; index += 1) {
        if (name == TERRAIN_NAMES[index]) {
            return index;
        }
    }
    return -1;
}

}  // namespace

bool terrain_valid(const std::string &name) {
    return terrain_index(name) >= 0;
}

void terrain_mods(const std::string &name, ll mods[5]) {
    int index = terrain_index(name);
    if (index < 0) {
        index = 0;
    }
    for (int slot = 0; slot < 5; slot += 1) {
        mods[slot] = TERRAIN_TABLE[index][slot];
    }
}

bool building_kind(const std::string &name) {
    return name == "FARM" || name == "MINE" || name == "MILL" || name == "BARRACKS";
}

void build_cost(const std::string &kind, ll *gold, ll *wood) {
    if (kind == "FARM") {
        *gold = 10;
        *wood = 20;
    } else if (kind == "MINE") {
        *gold = 15;
        *wood = 30;
    } else if (kind == "MILL") {
        *gold = 20;
        *wood = 10;
    } else {
        *gold = 30;
        *wood = 40;
    }
}

bool unit_kind(const std::string &name) {
    return name == "INF" || name == "ARCH" || name == "CAV";
}

void unit_cost(const std::string &name, ll *gold, ll *food, ll *wood, ll *strength) {
    if (name == "INF") {
        *gold = 3;
        *food = 2;
        *wood = 1;
        *strength = 1;
    } else if (name == "ARCH") {
        *gold = 4;
        *food = 2;
        *wood = 3;
        *strength = 2;
    } else {
        *gold = 6;
        *food = 4;
        *wood = 2;
        *strength = 3;
    }
}

ll Kingdom::score() const {
    ll base = gold / 10 + food / 10 + wood / 10;
    base += army + prestige;
    base += (farms + mines + mills + barracks) * 5;
    return base;
}

ll Kingdom::defense() const {
    ll mods[5];
    terrain_mods(terrain, mods);
    return (army * mods[3]) / 10000 + barracks * 8 + mills * 2;
}

Kingdom *Store::find(const std::string &id) {
    std::map<std::string, Kingdom>::iterator it = kingdoms.find(id);
    if (it == kingdoms.end()) {
        return nullptr;
    }
    return &it->second;
}

const Kingdom *Store::find(const std::string &id) const {
    std::map<std::string, Kingdom>::const_iterator it = kingdoms.find(id);
    if (it == kingdoms.end()) {
        return nullptr;
    }
    return &it->second;
}

void Store::put(const Kingdom &kingdom) {
    kingdoms[kingdom.id] = kingdom;
}

std::vector<std::string> Store::ids() const {
    std::vector<std::string> result;
    for (const auto &entry : kingdoms) {
        result.push_back(entry.first);
    }
    return result;
}

std::vector<std::string> Store::alive_ids() const {
    std::vector<std::string> result;
    for (const auto &entry : kingdoms) {
        if (entry.second.alive) {
            result.push_back(entry.first);
        }
    }
    return result;
}

Snapshot Store::capture() const {
    Snapshot snap;
    snap.rows.reserve(kingdoms.size());
    for (const auto &entry : kingdoms) {
        SnapshotRow row;
        row.id = entry.first;
        row.state = entry.second;
        snap.rows.push_back(row);
    }
    snap.tick = tick;
    snap.battles = battles;
    snap.conquests = conquests;
    return snap;
}

void Store::restore(const Snapshot &snap) {
    kingdoms.clear();
    for (const SnapshotRow &row : snap.rows) {
        kingdoms[row.id] = row.state;
    }
    tick = snap.tick;
    battles = snap.battles;
    conquests = snap.conquests;
}
