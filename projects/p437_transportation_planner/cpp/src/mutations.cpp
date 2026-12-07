#include "app.hpp"

std::string add_route(Store &state, const std::vector<std::string> &args) {
    if (args.size() != 7) {
        return "ERR ARG";
    }
    const std::string &rid = args[0];
    std::string mode = parse_mode(args[1]);
    std::string src = upper_copy(args[2]);
    std::string dst = upper_copy(args[3]);
    if (!is_ident(rid) || !is_code(src) || !is_code(dst)) {
        return "ERR ARG";
    }
    if (src == dst) {
        return "ERR ARG";
    }
    if (mode.empty()) {
        return "ERR MODE";
    }
    long long dist = 0;
    long long dur = 0;
    long long cost = 0;
    int s1 = parse_bounded(args[4], MIN_DIST, MAX_DIST, dist);
    int s2 = parse_bounded(args[5], MIN_DUR, MAX_DUR, dur);
    int s3 = parse_bounded(args[6], MIN_COST, MAX_COST, cost);
    if (s1 == 1 || s2 == 1 || s3 == 1) {
        return "ERR ARG";
    }
    if (s1 == 2 || s2 == 2 || s3 == 2) {
        return "ERR RANGE";
    }
    if (state.has(rid)) {
        return "ERR DUP";
    }
    Route route(rid, mode, src, dst, dist, dur, cost, state.next_stamp());
    state.put(route);
    Record record;
    record.kind = "ADD";
    record.rid = rid;
    state.history.push(record);
    return "OK ADD " + rid;
}

std::string update_route(Store &state, const std::vector<std::string> &args) {
    if (args.size() != 4) {
        return "ERR ARG";
    }
    const std::string &rid = args[0];
    if (!is_ident(rid)) {
        return "ERR ARG";
    }
    long long dist = 0;
    long long dur = 0;
    long long cost = 0;
    int s1 = parse_bounded(args[1], MIN_DIST, MAX_DIST, dist);
    int s2 = parse_bounded(args[2], MIN_DUR, MAX_DUR, dur);
    int s3 = parse_bounded(args[3], MIN_COST, MAX_COST, cost);
    if (s1 == 1 || s2 == 1 || s3 == 1) {
        return "ERR ARG";
    }
    if (s1 == 2 || s2 == 2 || s3 == 2) {
        return "ERR RANGE";
    }
    Route *route = state.get(rid);
    if (route == NULL) {
        return "ERR NOENT";
    }
    Record record;
    record.kind = "UPD";
    record.rid = rid;
    record.prev_dist = route->dist;
    record.prev_dur = route->dur;
    record.prev_cost = route->cost;
    state.history.push(record);
    route->apply_metrics(dist, dur, cost);
    state.invalidate();
    return "OK UPD " + rid + " " + std::to_string(dist) + " " +
           std::to_string(dur) + " " + std::to_string(cost);
}

std::string delete_route(Store &state, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ERR ARG";
    }
    const std::string &rid = args[0];
    if (!is_ident(rid)) {
        return "ERR ARG";
    }
    Route *route = state.get(rid);
    if (route == NULL) {
        return "ERR NOENT";
    }
    Record record;
    record.kind = "DEL";
    record.rid = rid;
    record.saved = route->clone();
    record.has_route = true;
    state.history.push(record);
    state.drop(rid);
    return "OK DEL " + rid;
}
