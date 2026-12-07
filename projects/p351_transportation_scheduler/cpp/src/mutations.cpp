#include "app.hpp"

#include <string>

std::string mutationAdd(Store &store, History &history, const Route &route) {
    if (static_cast<int>(history.ops.size()) >= MAX_HISTORY) {
        return "ERR FULL_HISTORY";
    }
    std::string status = storeAdd(store, route);
    if (status != "OK") {
        return status;
    }
    historyPush(history, "ADD", route);
    return "OK";
}

std::string mutationUpdate(Store &store, History &history, const std::string &id, int duration, int cost, int traffic) {
    Route *current = storeFind(store, id);
    if (current == nullptr) {
        return "ERR NOT_FOUND";
    }
    if (static_cast<int>(history.ops.size()) >= MAX_HISTORY) {
        return "ERR FULL_HISTORY";
    }
    historyPush(history, "UPDATE", *current);
    current->duration = duration;
    current->cost = cost;
    current->traffic = traffic;
    return "OK";
}

std::string mutationDelete(Store &store, History &history, const std::string &id) {
    Route *current = storeFind(store, id);
    if (current == nullptr) {
        return "ERR NOT_FOUND";
    }
    if (static_cast<int>(history.ops.size()) >= MAX_HISTORY) {
        return "ERR FULL_HISTORY";
    }
    historyPush(history, "DEL", *current);
    storeRemove(store, id);
    return "OK";
}
