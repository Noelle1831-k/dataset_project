#include "app.hpp"

#include <algorithm>
#include <string>
#include <vector>

using namespace std;

int storeSize(const Store &store) {
    return static_cast<int>(store.legs.size());
}

Leg *storeFind(Store &store, int legId) {
    for (size_t i = 0; i < store.legs.size(); i += 1) {
        if (store.legs[i].id == legId) {
            return &store.legs[i];
        }
    }
    return nullptr;
}

Leg *storeAlloc(Store &store, int mode, const string &src, const string &dst, long long dist, long long dur) {
    Leg leg;
    leg.id = store.nextId;
    leg.mode = mode;
    leg.src = src;
    leg.dst = dst;
    leg.dist = dist;
    leg.dur = dur;
    store.nextId += 1;
    store.legs.push_back(leg);
    return &store.legs.back();
}

bool storeDrop(Store &store, int legId) {
    for (size_t i = 0; i < store.legs.size(); i += 1) {
        if (store.legs[i].id == legId) {
            store.legs.erase(store.legs.begin() + static_cast<long>(i));
            return true;
        }
    }
    return false;
}

void storeRestore(Store &store, const Leg &leg) {
    size_t pos = 0;
    while (pos < store.legs.size() && store.legs[pos].id < leg.id) {
        pos += 1;
    }
    store.legs.insert(store.legs.begin() + static_cast<long>(pos), leg);
}

vector<Leg> storeOrdered(const Store &store) {
    vector<Leg> copy = store.legs;
    sort(copy.begin(), copy.end(), [](const Leg &a, const Leg &b) {
        return a.id < b.id;
    });
    return copy;
}

vector<Leg> storeByMode(const Store &store, int mode) {
    vector<Leg> result;
    for (const Leg &leg : storeOrdered(store)) {
        if (leg.mode == mode) {
            result.push_back(leg);
        }
    }
    return result;
}

bool storeTouch(Store &store, int legId, long long dist, long long dur) {
    Leg *leg = storeFind(store, legId);
    if (leg == nullptr) {
        return false;
    }
    leg->dist = dist;
    leg->dur = dur;
    return true;
}
