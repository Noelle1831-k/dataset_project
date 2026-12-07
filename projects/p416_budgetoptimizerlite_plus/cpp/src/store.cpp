#include "app.hpp"

using namespace std;

Entity *storeFind(Store &s, const string &eid) {
    map<string, Entity>::iterator it = s.items.find(eid);
    if (it == s.items.end()) {
        return NULL;
    }
    return &it->second;
}

bool storeInsert(Store &s, const Entity &ent) {
    if (s.items.size() >= 1024) {
        return false;
    }
    s.items[ent.eid] = ent;
    return true;
}

bool storeRemove(Store &s, const string &eid) {
    map<string, Entity>::iterator it = s.items.find(eid);
    if (it == s.items.end()) {
        return false;
    }
    s.items.erase(it);
    return true;
}

long long limitOf(const Store &s, const string &cat) {
    map<string, long long>::const_iterator it = s.limits.find(cat);
    if (it == s.limits.end()) {
        return 0;
    }
    return it->second;
}

bool setLimit(Store &s, const string &cat, long long cents) {
    if (cents == 0) {
        s.limits.erase(cat);
        return true;
    }
    if (s.limits.size() >= 64 && s.limits.find(cat) == s.limits.end()) {
        return false;
    }
    s.limits[cat] = cents;
    return true;
}
