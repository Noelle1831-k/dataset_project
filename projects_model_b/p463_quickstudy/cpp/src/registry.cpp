#include "common.hpp"

using namespace std;
using namespace engine;

bool Registry::contains(const string &sid) const {
    return items.find(sid) != items.end();
}

const Summary *Registry::find(const string &sid) const {
    auto it = items.find(sid);
    if (it == items.end()) {
        return nullptr;
    }
    return &it->second;
}

bool Registry::insert(const Summary &summary) {
    bool created = items.find(summary.sid) == items.end();
    items[summary.sid] = summary;
    if (created) {
        ++adds;
    }
    return created;
}

bool Registry::remove(const string &sid) {
    auto it = items.find(sid);
    if (it == items.end()) {
        return false;
    }
    items.erase(it);
    ++removes;
    return true;
}

size_t Registry::count() const {
    return items.size();
}

vector<Summary> Registry::records() const {
    vector<Summary> ordered;
    for (const auto &entry : items) {
        ordered.push_back(entry.second);
    }
    return ordered;
}
