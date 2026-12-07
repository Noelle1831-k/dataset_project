#include "app.hpp"

using namespace std;

int Scale::degrees() const {
    return static_cast<int>(pattern.size());
}

int Scale::span() const {
    return pattern[pattern.size() - 1];
}

Scale *Store::find(const string &scale_id) {
    map<string, Scale>::iterator found = items.find(scale_id);
    if (found == items.end()) {
        return NULL;
    }
    return &found->second;
}

bool Store::has(const string &scale_id) const {
    return items.find(scale_id) != items.end();
}

void Store::put(const Scale &scale) {
    if (items.find(scale.scale_id) == items.end()) {
        sequence += 1;
    }
    items[scale.scale_id] = scale;
}

bool Store::remove(const string &scale_id) {
    map<string, Scale>::iterator found = items.find(scale_id);
    if (found == items.end()) {
        return false;
    }
    items.erase(found);
    return true;
}

int Store::count() const {
    return static_cast<int>(items.size());
}

vector<Scale> Store::all_sorted() const {
    vector<Scale> ordered;
    for (map<string, Scale>::const_iterator it = items.begin(); it != items.end(); ++it) {
        ordered.push_back(it->second);
    }
    return ordered;
}
