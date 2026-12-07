#include "app.hpp"

namespace tp {

bool hasLeg(Store &store, const std::string &id) {
    return store.legs.find(id) != store.legs.end();
}

Leg *getLeg(Store &store, const std::string &id) {
    std::map<std::string, Leg>::iterator it = store.legs.find(id);
    if (it == store.legs.end()) {
        return NULL;
    }
    return &it->second;
}

void putLeg(Store &store, const Leg &leg) {
    store.legs[leg.id] = leg;
}

bool dropLeg(Store &store, const std::string &id) {
    std::map<std::string, Leg>::iterator it = store.legs.find(id);
    if (it == store.legs.end()) {
        return false;
    }
    store.legs.erase(it);
    return true;
}

std::vector<Leg> allSorted(Store &store) {
    std::vector<Leg> legs;
    std::map<std::string, Leg>::iterator it = store.legs.begin();
    while (it != store.legs.end()) {
        legs.push_back(it->second);
        ++it;
    }
    return legs;
}

}  // namespace tp
