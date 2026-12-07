#include "app.hpp"

using namespace std;

namespace urb {

District::District() : id(0), name(""), heat(0), crew(0), crimes(0), level(0) {}

District::District(int did, const string &label, int h, int c, int cr, int lv)
    : id(did), name(label), heat(h), crew(c), crimes(cr), level(lv) {}

World::World() {
    reset(0, 0, 0);
}

void World::reset(int sd, int cap, int limit) {
    seed = sd;
    capacity = cap;
    heatLimit = limit;
    districts.clear();
    hasInit = true;
    tick = 0;
}

void World::clear() {
    reset(0, 0, 0);
    hasInit = false;
}

int World::size() const {
    return static_cast<int>(districts.size());
}

District *World::find(int did) {
    map<int, District>::iterator it = districts.find(did);
    if (it == districts.end()) {
        return NULL;
    }
    return &it->second;
}

District *World::findByName(const string &label) {
    map<int, District>::iterator it = districts.begin();
    while (it != districts.end()) {
        if (it->second.name == label) {
            return &it->second;
        }
        ++it;
    }
    return NULL;
}

bool World::add(const District &node) {
    if (size() >= capacity) {
        return false;
    }
    districts[node.id] = node;
    return true;
}

bool World::remove(int did) {
    map<int, District>::iterator it = districts.find(did);
    if (it == districts.end()) {
        return false;
    }
    districts.erase(it);
    return true;
}

vector<District> World::ordered() const {
    vector<District> out;
    map<int, District>::const_iterator it = districts.begin();
    while (it != districts.end()) {
        out.push_back(it->second);
        ++it;
    }
    return out;
}

}  // namespace urb
