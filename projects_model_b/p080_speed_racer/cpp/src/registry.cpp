#include "common.hpp"
using namespace std;
using namespace engine;

bool Registry::has(const string &id) const {
    return items_.find(id) != items_.end();
}

bool Registry::add(const Racer &racer) {
    if (has(racer.id)) return false;
    items_[racer.id] = racer;
    return true;
}

Racer *Registry::get(const string &id) {
    auto found = items_.find(id);
    return found == items_.end() ? nullptr : &found->second;
}

vector<Racer> Registry::all() const {
    vector<Racer> entries;
    for (const auto &entry : items_) entries.push_back(entry.second);
    sort(entries.begin(), entries.end(), [](const Racer &left, const Racer &right) {
        return left.id < right.id;
    });
    return entries;
}

int Registry::count() const {
    return static_cast<int>(items_.size());
}

vector<Racer> Registry::snapshot() const {
    return all();
}

void Registry::restore(const vector<Racer> &records) {
    unordered_map<string, Racer> rebuilt;
    for (const Racer &racer : records) rebuilt[racer.id] = racer;
    items_ = rebuilt;
}
