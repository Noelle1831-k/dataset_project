#include "app.hpp"
#include <algorithm>

long long edgeWeight(const Route &route, const std::string &mode) {
    if (mode == "short") {
        return route.minutes * (100 + route.traffic);
    }
    if (mode == "cheap") {
        return route.cost * 100 + route.minutes;
    }
    return route.traffic * 100 + route.minutes;
}

std::vector<std::string> listRoutes(const TripStore &store,
                                    const std::vector<std::string> &tokens) {
    if (tokens.size() != 3) {
        return {"ERR ARG"};
    }
    if (!validCity(tokens[1]) || !validCity(tokens[2])) {
        return {"ERR ARG"};
    }
    std::vector<Route> matches;
    std::vector<Route> routes = sortedRoutes(store);
    for (std::size_t i = 0; i < routes.size(); i += 1) {
        if (routes[i].origin == tokens[1] && routes[i].dest == tokens[2]) {
            matches.push_back(routes[i]);
        }
    }
    std::vector<std::string> lines;
    lines.push_back("LIST " + std::to_string(matches.size()));
    for (std::size_t i = 0; i < matches.size(); i += 1) {
        const Route &route = matches[i];
        lines.push_back("R " + std::to_string(route.rid) + " " + route.origin +
                        " " + route.dest + " " + std::to_string(route.distance) +
                        " " + std::to_string(route.minutes) + " " +
                        std::to_string(route.cost) + " " +
                        std::to_string(route.traffic));
    }
    return lines;
}

struct PathState {
    long long weight = 0;
    long long minutes = 0;
    long long cost = 0;
    std::vector<int> ids;
};

static bool better(const PathState &candidate, const PathState &current) {
    if (candidate.weight != current.weight) {
        return candidate.weight < current.weight;
    }
    if (candidate.ids.size() != current.ids.size()) {
        return candidate.ids.size() < current.ids.size();
    }
    for (std::size_t i = 0; i < candidate.ids.size(); i += 1) {
        if (candidate.ids[i] != current.ids[i]) {
            return candidate.ids[i] < current.ids[i];
        }
    }
    return false;
}

std::vector<std::string> planTrip(const TripStore &store,
                                  const std::vector<std::string> &tokens) {
    if (tokens.size() != 4) {
        return {"ERR ARG"};
    }
    if (!validCity(tokens[1]) || !validCity(tokens[2]) ||
        !isMode(tokens[3])) {
        return {"ERR ARG"};
    }
    if (tokens[1] == tokens[2]) {
        return {"ERR SAME_CITY"};
    }
    std::map<std::string, PathState> state;
    PathState start;
    state[tokens[1]] = start;
    std::vector<Route> routes = sortedRoutes(store);
    int passes = std::max(1, cityCount(store));
    for (int pass = 0; pass < passes; pass += 1) {
        bool changed = false;
        for (std::size_t i = 0; i < routes.size(); i += 1) {
            const Route &route = routes[i];
            std::map<std::string, PathState>::iterator base = state.find(route.origin);
            if (base == state.end()) {
                continue;
            }
            PathState candidate;
            candidate.weight = base->second.weight + edgeWeight(route, tokens[3]);
            candidate.minutes = base->second.minutes + route.minutes;
            candidate.cost = base->second.cost + route.cost;
            candidate.ids = base->second.ids;
            candidate.ids.push_back(route.rid);
            std::map<std::string, PathState>::iterator found = state.find(route.dest);
            if (found == state.end() || better(candidate, found->second)) {
                state[route.dest] = candidate;
                changed = true;
            }
        }
        if (!changed) {
            break;
        }
    }
    std::map<std::string, PathState>::iterator final = state.find(tokens[2]);
    if (final == state.end()) {
        return {"ERR NO_PATH"};
    }
    std::string ids;
    for (std::size_t i = 0; i < final->second.ids.size(); i += 1) {
        if (i > 0) {
            ids += ",";
        }
        ids += std::to_string(final->second.ids[i]);
    }
    return {"PLAN " + std::to_string(final->second.weight) + " " +
            std::to_string(final->second.minutes) + " " +
            std::to_string(final->second.cost) + " " +
            std::to_string(final->second.ids.size()) + " " + ids};
}
