#include "app.hpp"

using namespace std;

Session::Session() : ident(0), notes() {}

Session::Session(int id, const vector<int> &values) : ident(id), notes(values) {}

void Session::replace(const vector<int> &values) {
    notes = values;
}

int Session::size() const {
    return static_cast<int>(notes.size());
}

Store::Store() : items() {}

int Store::count() const {
    return static_cast<int>(items.size());
}

bool Store::has(int ident) const {
    return items.find(ident) != items.end();
}

Session *Store::get(int ident) {
    map<int, Session>::iterator found = items.find(ident);
    if (found == items.end()) {
        return nullptr;
    }
    return &found->second;
}

bool Store::insert(int ident, const vector<int> &notes) {
    if (items.find(ident) != items.end()) {
        return false;
    }
    items.insert(make_pair(ident, Session(ident, notes)));
    return true;
}

bool Store::update(int ident, const vector<int> &notes) {
    map<int, Session>::iterator found = items.find(ident);
    if (found == items.end()) {
        return false;
    }
    found->second.replace(notes);
    return true;
}

bool Store::remove(int ident, vector<int> &removed) {
    map<int, Session>::iterator found = items.find(ident);
    if (found == items.end()) {
        return false;
    }
    removed = found->second.notes;
    items.erase(found);
    return true;
}

vector<int> Store::ids() const {
    vector<int> ordered;
    for (map<int, Session>::const_iterator it = items.begin(); it != items.end();
         ++it) {
        ordered.push_back(it->first);
    }
    return ordered;
}

void Store::clear() {
    items.clear();
}
