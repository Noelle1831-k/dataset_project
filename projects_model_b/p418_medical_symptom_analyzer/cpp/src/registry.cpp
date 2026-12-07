#include "common.hpp"

using namespace std;
using namespace engine;

int Registry::count() const {
    return static_cast<int>(items.size());
}

const Condition* Registry::get(const string& cid) const {
    map<string, Condition>::const_iterator it = items.find(cid);
    if (it == items.end()) return nullptr;
    return &it->second;
}

bool Registry::add(const Condition& cond) {
    if (items.find(cond.cid) != items.end()) return false;
    if (static_cast<int>(items.size()) >= MAX_RECORDS) return false;
    items[cond.cid] = cond;
    return true;
}

bool Registry::replace(const Condition& cond) {
    map<string, Condition>::iterator it = items.find(cond.cid);
    if (it == items.end()) return false;
    it->second = cond;
    return true;
}

bool Registry::remove(const string& cid) {
    return items.erase(cid) > 0;
}

vector<string> Registry::ids() const {
    vector<string> out;
    for (map<string, Condition>::const_iterator it = items.begin(); it != items.end(); ++it) {
        out.push_back(it->first);
    }
    return out;
}

vector<Condition> Registry::values() const {
    vector<Condition> out;
    for (map<string, Condition>::const_iterator it = items.begin(); it != items.end(); ++it) {
        out.push_back(it->second);
    }
    return out;
}

vector<string> Registry::symptomUnion() const {
    set<string> unionSet;
    for (map<string, Condition>::const_iterator it = items.begin(); it != items.end(); ++it) {
        for (size_t i = 0; i < it->second.symptoms.size(); ++i) {
            unionSet.insert(it->second.symptoms[i]);
        }
    }
    return vector<string>(unionSet.begin(), unionSet.end());
}

vector<Condition> Registry::snapshot() const {
    return values();
}

void Registry::restore(const vector<Condition>& frame) {
    items.clear();
    for (size_t i = 0; i < frame.size(); ++i) {
        items[frame[i].cid] = frame[i];
    }
}
