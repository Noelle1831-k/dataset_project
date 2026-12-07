#include "app.hpp"

#include <algorithm>

using namespace std;

int heroTotal(const Hero &hero) {
    return hero.atk + hero.dfn + hero.util;
}

void storeReset(Store &store) {
    store.heroes.clear();
    clearFormation(store);
}

void clearFormation(Store &store) {
    store.formation.clear();
    store.formationScore = 0;
    store.hasFormation = false;
}

Hero *storeFind(Store &store, const string &hid) {
    for (size_t i = 0; i < store.heroes.size(); i += 1) {
        if (store.heroes[i].hid == hid) {
            return &store.heroes[i];
        }
    }
    return NULL;
}

bool storeAdd(Store &store, const Hero &hero) {
    if ((int)store.heroes.size() >= MAX_HEROES) {
        return false;
    }
    for (size_t i = 0; i < store.heroes.size(); i += 1) {
        if (store.heroes[i].hid == hero.hid) {
            return false;
        }
    }
    store.heroes.push_back(hero);
    clearFormation(store);
    return true;
}

bool storeRemove(Store &store, const string &hid) {
    for (size_t i = 0; i < store.heroes.size(); i += 1) {
        if (store.heroes[i].hid == hid) {
            store.heroes.erase(store.heroes.begin() + (int)i);
            clearFormation(store);
            return true;
        }
    }
    return false;
}

vector<Hero> sortedHeroes(const Store &store) {
    vector<Hero> arr = store.heroes;
    sort(arr.begin(), arr.end(), [](const Hero &left, const Hero &right) {
        return left.hid < right.hid;
    });
    return arr;
}

vector<int> roleCounts(const Store &store) {
    vector<int> counts(ROLE_COUNT, 0);
    for (int r = 0; r < ROLE_COUNT; r += 1) {
        for (size_t i = 0; i < store.heroes.size(); i += 1) {
            if (store.heroes[i].role == ROLE_NAMES[r]) {
                counts[r] += 1;
            }
        }
    }
    return counts;
}

vector<Hero> snapshot(const Store &store) {
    return store.heroes;
}

void restoreSnapshot(Store &store, const vector<Hero> &snap) {
    store.heroes = snap;
    clearFormation(store);
}
