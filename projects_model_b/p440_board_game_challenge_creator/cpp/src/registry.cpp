#include "common.hpp"

using namespace std;

namespace engine {

Status Registry::add(const Challenge &challenge) {
    if (items.find(challenge.cid) != items.end()) {
        return Status::Duplicate;
    }
    items[challenge.cid] = challenge;
    rev += 1;
    return Status::Ok;
}

Challenge *Registry::get(const string &cid) {
    auto it = items.find(cid);
    if (it == items.end()) {
        return nullptr;
    }
    return &it->second;
}

const Challenge *Registry::get(const string &cid) const {
    auto it = items.find(cid);
    if (it == items.end()) {
        return nullptr;
    }
    return &it->second;
}

bool Registry::has(const string &cid) const {
    return items.find(cid) != items.end();
}

size_t Registry::size() const {
    return items.size();
}

vector<string> Registry::ids() const {
    vector<string> ordered;
    for (const auto &entry : items) {
        ordered.push_back(entry.first);
    }
    return ordered;
}

vector<const Challenge *> Registry::all() const {
    vector<const Challenge *> rows;
    for (const auto &entry : items) {
        if (valid_state(entry.second)) {
            rows.push_back(&entry.second);
        }
    }
    return rows;
}

i64 Registry::bump() {
    rev += 1;
    return rev;
}

Snapshot Registry::snapshot() const {
    Snapshot frozen;
    frozen.rev = rev;
    frozen.items = items;
    return frozen;
}

void Registry::restore(const Snapshot &snapshot) {
    items = snapshot.items;
    rev = snapshot.rev;
}

}  // namespace engine
