#include "app.hpp"

bool queryMatches(const Route &route, const std::string &origin, const std::string &destination, int maxCost) {
    if (route.origin != origin) {
        return false;
    }
    if (route.destination != destination) {
        return false;
    }
    if (route.cost > maxCost) {
        return false;
    }
    return true;
}

std::vector<Route> querySelect(Store &store, const std::string &origin, const std::string &destination, int maxCost) {
    std::vector<Route> found;
    std::vector<Route> ordered = storeOrdered(store);
    for (std::size_t i = 0; i < ordered.size(); i += 1) {
        if (queryMatches(ordered[i], origin, destination, maxCost)) {
            found.push_back(ordered[i]);
        }
    }
    return found;
}

std::string routeRender(const Route &route) {
    std::string text = "ROUTE " + route.id + " " + route.origin;
    text += " " + route.destination + " " + route.mode;
    text += " " + std::to_string(route.distance) + " " + std::to_string(route.duration);
    text += " " + std::to_string(route.cost) + " " + std::to_string(route.traffic);
    text += " " + std::to_string(effectiveTime(route));
    return text;
}
