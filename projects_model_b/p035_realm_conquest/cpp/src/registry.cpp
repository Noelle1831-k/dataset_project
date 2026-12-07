#include "common.hpp"

using namespace std;
using namespace engine;

Realm *Registry::find_realm(const string &name) {
    for (Realm &realm : realms) {
        if (realm.name == name) {
            return &realm;
        }
    }
    return nullptr;
}

const Realm *Registry::find_realm(const string &name) const {
    for (const Realm &realm : realms) {
        if (realm.name == name) {
            return &realm;
        }
    }
    return nullptr;
}

Army *Registry::find_army(const string &ident) {
    for (Army &army : armies) {
        if (army.ident == ident) {
            return &army;
        }
    }
    return nullptr;
}

const Army *Registry::find_army(const string &ident) const {
    for (const Army &army : armies) {
        if (army.ident == ident) {
            return &army;
        }
    }
    return nullptr;
}

int Registry::count_realm_armies(const string &name) const {
    int count = 0;
    for (const Army &army : armies) {
        if (army.realm == name) {
            ++count;
        }
    }
    return count;
}

i64 Registry::living_troops(const string &name) const {
    i64 total = 0;
    for (const Army &army : armies) {
        if (army.realm == name && army.status == "home") {
            total += army.troops;
        }
    }
    return total;
}
