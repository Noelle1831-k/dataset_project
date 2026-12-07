#include "app.hpp"

const Route *findRoute(const TripStore &store, int rid) {
    std::map<int, Route>::const_iterator it = store.routes.find(rid);
    if (it == store.routes.end()) {
        return nullptr;
    }
    return &it->second;
}

Route *findRoute(TripStore &store, int rid) {
    std::map<int, Route>::iterator it = store.routes.find(rid);
    if (it == store.routes.end()) {
        return nullptr;
    }
    return &it->second;
}

bool storeHasCapacity(const TripStore &store) {
    return store.routes.size() < 200;
}

void storeInsert(TripStore &store, const Route &route) {
    store.routes[route.rid] = route;
}

void storeRemove(TripStore &store, int rid) {
    store.routes.erase(rid);
}

std::vector<Route> sortedRoutes(const TripStore &store) {
    std::vector<Route> result;
    result.reserve(store.routes.size());
    for (std::map<int, Route>::const_iterator it = store.routes.begin();
         it != store.routes.end(); ++it) {
        result.push_back(it->second);
    }
    return result;
}

int cityCount(const TripStore &store) {
    std::set<std::string> names;
    for (std::map<int, Route>::const_iterator it = store.routes.begin();
         it != store.routes.end(); ++it) {
        names.insert(it->second.origin);
        names.insert(it->second.dest);
    }
    return static_cast<int>(names.size());
}
