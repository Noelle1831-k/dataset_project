#include "app.hpp"

#include <algorithm>

Route *storeFind(Store &store, const std::string &id) {
    for (std::size_t i = 0; i < store.routes.size(); i += 1) {
        if (store.routes[i].id == id) {
            return &store.routes[i];
        }
    }
    return nullptr;
}

std::string storeAdd(Store &store, const Route &route) {
    if (static_cast<int>(store.routes.size()) >= MAX_ROUTES) {
        return "ERR FULL";
    }
    if (storeFind(store, route.id) != nullptr) {
        return "ERR DUP_ID";
    }
    store.routes.push_back(route);
    return "OK";
}

bool storeRemove(Store &store, const std::string &id) {
    for (std::size_t i = 0; i < store.routes.size(); i += 1) {
        if (store.routes[i].id == id) {
            store.routes.erase(store.routes.begin() + static_cast<long>(i));
            return true;
        }
    }
    return false;
}

int storeCount(const Store &store) {
    int total = 0;
    for (std::size_t i = 0; i < store.routes.size(); i += 1) {
        total += 1;
    }
    return total;
}

std::vector<Route> storeOrdered(const Store &store) {
    std::vector<Route> items = store.routes;
    std::sort(items.begin(), items.end(), [](const Route &left, const Route &right) {
        return left.id < right.id;
    });
    return items;
}

int effectiveTime(const Route &route) {
    long long extra = static_cast<long long>(route.duration) * route.traffic / 100;
    return route.duration + static_cast<int>(extra);
}

Route routeCopy(const Route &route) {
    Route copy = route;
    return copy;
}
