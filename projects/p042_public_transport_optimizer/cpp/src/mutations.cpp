#include "app.hpp"

using namespace std;

bool parse_route_numbers(const string &minutes_token, const string &fare_token,
                         const string &dist_token, Route &target, string &code) {
    int minutes = 0;
    if (!parse_integer(minutes_token, minutes)) {
        code = "BAD_INT";
        return false;
    }
    int fare = 0;
    if (!parse_integer(fare_token, fare)) {
        code = "BAD_INT";
        return false;
    }
    int dist = 0;
    if (!parse_integer(dist_token, dist)) {
        code = "BAD_INT";
        return false;
    }
    if (!in_range(minutes, 1, MAX_MINUTES)) {
        code = "RANGE";
        return false;
    }
    if (!in_range(fare, 0, MAX_FARE)) {
        code = "RANGE";
        return false;
    }
    if (!in_range(dist, 0, MAX_DIST)) {
        code = "RANGE";
        return false;
    }
    target.minutes = minutes;
    target.fare = fare;
    target.dist = dist;
    code = "";
    return true;
}

string mutation_stop_add(Store &store, History &history, const vector<string> &args) {
    if (args.size() != 2) {
        return "ARG_COUNT";
    }
    const string &stop_id = args[0];
    if (!valid_id(stop_id)) {
        return "BAD_ID";
    }
    int zone = 0;
    if (!parse_integer(args[1], zone)) {
        return "BAD_INT";
    }
    if (!in_range(zone, 1, 99)) {
        return "RANGE";
    }
    if (store_has_stop(store, stop_id)) {
        return "DUP_STOP";
    }
    if (!store_add_stop(store, stop_id, zone)) {
        return "CAPACITY";
    }
    history_record(history, "STOP_ADD", stop_id, nullptr);
    return "";
}

string mutation_route_add(Store &store, History &history, const vector<string> &args) {
    if (args.size() != 6) {
        return "ARG_COUNT";
    }
    const string &route_id = args[0];
    const string &src = args[1];
    const string &dst = args[2];
    if (!valid_id(route_id) || !valid_id(src) || !valid_id(dst)) {
        return "BAD_ID";
    }
    Route numbers;
    string code;
    if (!parse_route_numbers(args[3], args[4], args[5], numbers, code)) {
        return code;
    }
    if (!store_has_stop(store, src) || !store_has_stop(store, dst)) {
        return "NO_STOP";
    }
    if (src == dst) {
        return "SELF_LOOP";
    }
    if (store_has_route(store, route_id)) {
        return "DUP_ROUTE";
    }
    Route route;
    route.id = route_id;
    route.from = src;
    route.to = dst;
    route.minutes = numbers.minutes;
    route.fare = numbers.fare;
    route.dist = numbers.dist;
    if (!store_add_route(store, route)) {
        return "CAPACITY";
    }
    history_record(history, "ROUTE_ADD", route_id, nullptr);
    return "";
}

string mutation_route_upd(Store &store, History &history, const vector<string> &args) {
    if (args.size() != 4) {
        return "ARG_COUNT";
    }
    const string &route_id = args[0];
    if (!valid_id(route_id)) {
        return "BAD_ID";
    }
    Route numbers;
    string code;
    if (!parse_route_numbers(args[1], args[2], args[3], numbers, code)) {
        return code;
    }
    const Route *old_route = store_get_route(store, route_id);
    if (old_route == nullptr) {
        return "NO_ROUTE";
    }
    Route updated = *old_route;
    updated.minutes = numbers.minutes;
    updated.fare = numbers.fare;
    updated.dist = numbers.dist;
    Route old_copy = *old_route;
    store_add_route(store, updated);
    history_record(history, "ROUTE_UPD", route_id, &old_copy);
    return "";
}

string mutation_route_del(Store &store, History &history, const vector<string> &args) {
    if (args.size() != 1) {
        return "ARG_COUNT";
    }
    const string &route_id = args[0];
    if (!valid_id(route_id)) {
        return "BAD_ID";
    }
    const Route *old_route = store_get_route(store, route_id);
    if (old_route == nullptr) {
        return "NO_ROUTE";
    }
    Route old_copy = *old_route;
    store_remove_route(store, route_id);
    history_record(history, "ROUTE_DEL", route_id, &old_copy);
    return "";
}
