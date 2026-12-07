#include "common.hpp"

using namespace std;
using namespace engine;

void Registry::clear() {
    items.clear();
}

bool Registry::add(const Racer& racer) {
    if (static_cast<i64>(items.size()) >= MAX_RACERS) {
        return false;
    }
    if (items.find(racer.ident) != items.end()) {
        return false;
    }
    items.emplace(racer.ident, racer);
    return true;
}

Racer* Registry::get(const string& ident) {
    auto found = items.find(ident);
    return found == items.end() ? nullptr : &found->second;
}

const Racer* Registry::get(const string& ident) const {
    auto found = items.find(ident);
    return found == items.end() ? nullptr : &found->second;
}

bool Registry::remove(const string& ident) {
    return items.erase(ident) > 0;
}

i64 Registry::count() const {
    return static_cast<i64>(items.size());
}

vector<Racer> Registry::racers() const {
    vector<Racer> list;
    for (const auto& entry : items) {
        list.push_back(entry.second);
    }
    return list;
}

vector<Racer> Registry::snapshot() const {
    vector<Racer> list;
    for (const auto& entry : items) {
        list.push_back(entry.second);
    }
    return list;
}

void Registry::restore(const vector<Racer>& snapshot) {
    items.clear();
    for (const Racer& racer : snapshot) {
        items[racer.ident] = racer;
    }
}
