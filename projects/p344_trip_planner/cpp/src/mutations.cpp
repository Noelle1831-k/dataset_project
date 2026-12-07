#include "app.hpp"
#include <array>

static bool readField(const std::string &field, long long &low, long long &high) {
    if (field == "distance") {
        low = 1;
        high = 10000;
        return true;
    }
    if (field == "minutes") {
        low = 1;
        high = 100000;
        return true;
    }
    if (field == "cost") {
        low = 0;
        high = 10000000;
        return true;
    }
    if (field == "traffic") {
        low = 0;
        high = 100;
        return true;
    }
    return false;
}

static void applyField(Route &route, const std::string &field, long long value) {
    if (field == "distance") {
        route.distance = value;
    } else if (field == "minutes") {
        route.minutes = value;
    } else if (field == "cost") {
        route.cost = value;
    } else {
        route.traffic = value;
    }
}

std::vector<std::string> addRoute(TripStore &store, TripHistory &history,
                                  const std::vector<std::string> &tokens) {
    Route route;
    if (!parseRouteArgs(tokens, route)) {
        return {"ERR ARG"};
    }
    if (findRoute(store, route.rid) != nullptr) {
        return {"ERR DUP_ID"};
    }
    if (!storeHasCapacity(store)) {
        return {"ERR FULL"};
    }
    storeInsert(store, route);
    historyRecord(history, "ADD", nullptr, &route);
    return {"OK ADD " + std::to_string(route.rid)};
}

std::vector<std::string> updateRoute(TripStore &store, TripHistory &history,
                                     const std::vector<std::string> &tokens) {
    if (tokens.size() != 4) {
        return {"ERR ARG"};
    }
    long long rid = 0;
    if (!parseRange(tokens[1], 1, 999999, rid)) {
        return {"ERR ARG"};
    }
    long long low = 0;
    long long high = 0;
    if (!readField(tokens[2], low, high)) {
        return {"ERR FIELD"};
    }
    long long value = 0;
    if (!parseRange(tokens[3], low, high, value)) {
        return {"ERR RANGE"};
    }
    Route *route = findRoute(store, static_cast<int>(rid));
    if (route == nullptr) {
        return {"ERR NOT_FOUND"};
    }
    Route before = *route;
    applyField(*route, tokens[2], value);
    historyRecord(history, "UPDATE", &before, route);
    return {"OK UPDATE " + std::to_string(rid)};
}

std::vector<std::string> deleteRoute(TripStore &store, TripHistory &history,
                                     const std::vector<std::string> &tokens) {
    if (tokens.size() != 2) {
        return {"ERR ARG"};
    }
    long long rid = 0;
    if (!parseRange(tokens[1], 1, 999999, rid)) {
        return {"ERR ARG"};
    }
    Route *route = findRoute(store, static_cast<int>(rid));
    if (route == nullptr) {
        return {"ERR NOT_FOUND"};
    }
    Route before = *route;
    storeRemove(store, static_cast<int>(rid));
    historyRecord(history, "DEL", &before, nullptr);
    return {"OK DEL " + std::to_string(rid)};
}
