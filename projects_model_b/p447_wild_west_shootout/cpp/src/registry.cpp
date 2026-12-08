#include "common.hpp"

using namespace std;
using namespace engine;

void Registry::add(const Combatant& entity) {
    if (items.count(entity.ident) != 0) {
        throw DomainError("DUP");
    }
    items[entity.ident] = entity;
    ++turn;
}

Combatant* Registry::get(const string& ident) {
    auto found = items.find(dom_lower(ident));
    return found == items.end() ? nullptr : &found->second;
}

const Combatant* Registry::get(const string& ident) const {
    auto found = items.find(dom_lower(ident));
    return found == items.end() ? nullptr : &found->second;
}

Combatant& Registry::require(const string& ident) {
    Combatant* entity = get(ident);
    if (entity == nullptr) {
        throw DomainError("NOT_FOUND");
    }
    return *entity;
}

Combatant Registry::remove(const string& ident) {
    Combatant& entity = require(ident);
    Combatant removed = entity;
    items.erase(entity.ident);
    ++turn;
    return removed;
}

vector<Combatant> Registry::all() const {
    vector<string> keys;
    keys.reserve(items.size());
    for (const auto& entry : items) {
        keys.push_back(entry.first);
    }
    sort(keys.begin(), keys.end());
    vector<Combatant> rows;
    rows.reserve(keys.size());
    for (const string& key : keys) {
        rows.push_back(items.at(key));
    }
    return rows;
}

Snapshot Registry::snapshot() const {
    Snapshot image;
    image.turn = turn;
    for (const auto& entry : items) {
        image.clones[entry.first] = dom_clone(entry.second);
    }
    return image;
}

void Registry::restore(const Snapshot& image) {
    turn = image.turn;
    items.clear();
    for (const auto& entry : image.clones) {
        items[entry.first] = dom_clone(entry.second);
    }
}

Counters Registry::aggregate() const {
    Counters counters;
    for (const auto& entry : items) {
        const Combatant& entity = entry.second;
        ++counters.entities;
        if (entity.status == "up") {
            ++counters.up;
        } else {
            ++counters.down;
        }
        counters.kills += entity.kills;
        counters.bounty += entity.bounty;
    }
    return counters;
}
