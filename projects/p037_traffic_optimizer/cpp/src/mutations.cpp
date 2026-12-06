#include "app.hpp"

std::string cmd_add(Store &store, History &history, const std::vector<std::string> &args) {
    if (!argument_count(args, 7)) {
        return "ERR ARGS";
    }
    std::vector<long long> values;
    if (!parse_ints(args, values)) {
        return "ERR ARGS";
    }
    long long road_id = values[0];
    long long src = values[1];
    long long dst = values[2];
    long long distance = values[3];
    long long speed = values[4];
    long long congestion = values[5];
    long long accidents = values[6];
    bool valid = in_range(road_id, 1, 100000) && in_range(src, 1, MAX_NODE) &&
                 in_range(dst, 1, MAX_NODE) && in_range(distance, 1, 1000000) &&
                 in_range(speed, 1, 1000) && in_range(congestion, 0, 10) &&
                 in_range(accidents, 0, 20);
    if (!valid) {
        return "ERR RANGE";
    }
    if (store.find(static_cast<int>(road_id)) >= 0) {
        return "ERR DUP";
    }
    if (static_cast<int>(store.roads.size()) >= MAX_ROADS) {
        return "ERR LIMIT";
    }
    Road road;
    road.road_id = static_cast<int>(road_id);
    road.src = static_cast<int>(src);
    road.dst = static_cast<int>(dst);
    road.distance = static_cast<int>(distance);
    road.speed = static_cast<int>(speed);
    road.congestion = static_cast<int>(congestion);
    road.accidents = static_cast<int>(accidents);
    road.active = true;
    int index = store.add(road);
    history.record_add(index);
    return "OK ADD " + std::to_string(road_id);
}

std::string cmd_update(Store &store, History &history, const std::vector<std::string> &args) {
    if (!argument_count(args, 3)) {
        return "ERR ARGS";
    }
    std::vector<long long> values;
    if (!parse_ints(args, values)) {
        return "ERR ARGS";
    }
    if (!in_range(values[0], 1, 100000)) {
        return "ERR RANGE";
    }
    if (!in_range(values[1], 0, 10) || !in_range(values[2], 0, 20)) {
        return "ERR RANGE";
    }
    int index = store.find(static_cast<int>(values[0]));
    if (index < 0) {
        return "ERR NOTFOUND";
    }
    Road &road = store.roads[index];
    history.record_update(index, road.congestion, road.accidents);
    road.congestion = static_cast<int>(values[1]);
    road.accidents = static_cast<int>(values[2]);
    return "OK UPDATE " + std::to_string(values[0]);
}

std::string cmd_del(Store &store, History &history, const std::vector<std::string> &args) {
    if (!argument_count(args, 1)) {
        return "ERR ARGS";
    }
    std::vector<long long> values;
    if (!parse_ints(args, values)) {
        return "ERR ARGS";
    }
    if (!in_range(values[0], 1, 100000)) {
        return "ERR RANGE";
    }
    int index = store.find(static_cast<int>(values[0]));
    if (index < 0) {
        return "ERR NOTFOUND";
    }
    history.record_delete(index);
    store.deactivate(index);
    return "OK DEL " + std::to_string(values[0]);
}

std::string apply_undo(Store &store, History &history) {
    std::string action = history.undo(store);
    if (action.empty()) {
        return "ERR EMPTY";
    }
    return "OK UNDO " + action;
}
