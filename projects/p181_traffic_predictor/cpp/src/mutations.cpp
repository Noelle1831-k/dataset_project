#include "app.hpp"

using namespace std;

static Obs blank_obs() {
    Obs blank;
    blank.used = false;
    blank.vehicles = 0;
    blank.speed = 0;
    blank.occ = 0;
    return blank;
}

string cmd_add(Store &st, History &hist, const vector<string> &tokens) {
    int sid = 0;
    string err;
    if (!parse_bounded(tokens[1], 1, MAX_ID, sid, err)) {
        return err;
    }
    if (!valid_name(tokens[2])) {
        return "ERR TYPE";
    }
    if (!parse_class(tokens[3])) {
        return "ERR TYPE";
    }
    int lanes = 0;
    if (!parse_bounded(tokens[4], 1, MAX_LANES, lanes, err)) {
        return err;
    }
    int length_m = 0;
    if (!parse_bounded(tokens[5], 10, 100000, length_m, err)) {
        return err;
    }
    if (store_has(st, sid)) {
        return "ERR DUP";
    }
    if (store_count(st) >= MAX_SEGMENTS) {
        return "ERR FULL";
    }
    Segment seg = make_segment(sid, tokens[2], tokens[3], lanes, length_m);
    store_add(st, seg);
    history_record_add(hist, sid);
    return "OK ADD " + to_string(sid);
}

string cmd_obs(Store &st, History &hist, const vector<string> &tokens) {
    int sid = 0;
    string err;
    if (!parse_bounded(tokens[1], 1, MAX_ID, sid, err)) {
        return err;
    }
    if (!store_has(st, sid)) {
        return "ERR NOTFOUND";
    }
    int hour = 0;
    if (!parse_bounded(tokens[2], 0, MAX_HOUR, hour, err)) {
        return err;
    }
    int vehicles = 0;
    if (!parse_bounded(tokens[3], 0, 100000, vehicles, err)) {
        return err;
    }
    int speed = 0;
    if (!parse_bounded(tokens[4], 0, 200, speed, err)) {
        return err;
    }
    int occ = 0;
    if (!parse_bounded(tokens[5], 0, 10000, occ, err)) {
        return err;
    }
    Segment *seg = store_get(st, sid);
    Obs prev = blank_obs();
    bool had_prev = put_obs(*seg, hour, vehicles, speed, occ, prev);
    history_record_obs(hist, sid, hour, had_prev, prev);
    return "OK OBS " + to_string(sid) + " " + to_string(hour) + " " + to_string(vehicles);
}

string cmd_del(Store &st, History &hist, const vector<string> &tokens) {
    int sid = 0;
    string err;
    if (!parse_bounded(tokens[1], 1, MAX_ID, sid, err)) {
        return err;
    }
    if (!store_has(st, sid)) {
        return "ERR NOTFOUND";
    }
    Segment *seg = store_get(st, sid);
    history_record_del(hist, *seg);
    store_remove(st, sid);
    return "OK DEL " + to_string(sid);
}

string cmd_undo(Store &st, History &hist) {
    string kind = history_undo(hist, st);
    if (kind.empty()) {
        return "ERR EMPTY";
    }
    return "OK UNDO " + kind;
}
