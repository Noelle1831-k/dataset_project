#include "app.hpp"

static Leg build_leg(const string &rid, const string &name, const string &mode,
                     int start, int end, int dist, int cost) {
    if (end <= start) {
        throw AppError("ARG");
    }
    Leg leg;
    leg.id = rid;
    leg.name = name;
    leg.mode = mode;
    leg.start = start;
    leg.end = end;
    leg.dist = dist;
    leg.cost = cost;
    leg.seq = -1;
    return leg;
}

static bool set_field(Leg &leg, const string &field, const string &token) {
    if (field == "name") {
        leg.name = parse_name(token);
        return true;
    }
    if (field == "mode") {
        leg.mode = parse_mode(token);
        return true;
    }
    if (field == "start") {
        leg.start = parse_int(token, 0, START_MAX);
        return true;
    }
    if (field == "end") {
        leg.end = parse_int(token, 0, START_MAX);
        return true;
    }
    if (field == "dist") {
        leg.dist = parse_int(token, 1, DIST_MAX);
        return true;
    }
    leg.cost = parse_int(token, 0, COST_MAX);
    return true;
}

vector<string> add_leg(Store &st, const string &rid, const string &name,
                       const string &mode, int start, int end, int dist,
                       int cost) {
    if (store_has(st, rid)) {
        throw AppError("DUP");
    }
    if (store_count(st) >= MAX_ROUTES) {
        throw AppError("CAP");
    }
    Leg leg = build_leg(rid, name, mode, start, end, dist, cost);
    store_insert(st, leg);
    HistoryEntry entry;
    entry.kind = "add";
    entry.id = rid;
    entry.field = "";
    entry.snapshot = leg;
    store_record(st, entry);
    vector<string> lines;
    lines.push_back("OK ADDED " + rid + " " + std::to_string(store_count(st)));
    return lines;
}

vector<string> update_leg(Store &st, const string &rid, const string &field,
                          const string &token) {
    Leg &leg = store_need(st, rid);
    Leg probe = leg;
    set_field(probe, field, token);
    if (probe.end <= probe.start) {
        throw AppError("ARG");
    }
    Leg before = leg;
    set_field(leg, field, token);
    HistoryEntry entry;
    entry.kind = "update";
    entry.id = rid;
    entry.field = field;
    entry.snapshot = before;
    store_record(st, entry);
    vector<string> lines;
    lines.push_back("OK UPDATED " + rid + " " + field + " " +
                    std::to_string(store_count(st)));
    return lines;
}

vector<string> delete_leg(Store &st, const string &rid) {
    Leg &leg = store_need(st, rid);
    Leg snapshot = leg;
    store_remove(st, rid);
    HistoryEntry entry;
    entry.kind = "del";
    entry.id = rid;
    entry.field = "";
    entry.snapshot = snapshot;
    store_record(st, entry);
    vector<string> lines;
    lines.push_back("OK DELETED " + rid + " " + std::to_string(store_count(st)));
    return lines;
}
