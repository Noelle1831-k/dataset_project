#include "common.hpp"
using namespace std;
using namespace engine;

int Registry::size() const { return static_cast<int>(entities.size()); }

bool Registry::has(const string &ident) const { return entities.find(ident) != entities.end(); }

Entity *Registry::get(const string &ident) {
    auto it = entities.find(ident);
    return it == entities.end() ? nullptr : &it->second;
}

bool Registry::add(const Entity &entity) {
    if (has(entity.ident) || size() >= 100) return false;
    entities[entity.ident] = entity;
    ++created;
    ++mutations;
    return true;
}

bool Registry::remove(const string &ident) {
    auto it = entities.find(ident);
    if (it == entities.end()) return false;
    entities.erase(it);
    ++deleted;
    ++mutations;
    return true;
}

void Registry::mark_mutation() { ++mutations; }

vector<Entity> Registry::ordered() const {
    vector<Entity> rows;
    for (const auto &item : entities) rows.push_back(item.second);
    return rows;
}

Registry Registry::clone() const {
    Registry copy;
    copy.entities = entities;
    copy.created = created;
    copy.deleted = deleted;
    copy.mutations = mutations;
    return copy;
}
