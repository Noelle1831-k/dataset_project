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

static void trim_history(History &hist) {
    if ((int)hist.stack.size() >= MAX_HISTORY) {
        hist.stack.erase(hist.stack.begin());
    }
}

void history_record_add(History &hist, int sid) {
    trim_history(hist);
    Action act;
    act.kind = "ADD";
    act.sid = sid;
    act.hour = -1;
    act.had_prev = false;
    act.prev = blank_obs();
    hist.stack.push_back(act);
}

void history_record_del(History &hist, const Segment &seg) {
    trim_history(hist);
    Action act;
    act.kind = "DEL";
    act.sid = seg.sid;
    act.snap = take_snapshot(seg);
    act.hour = -1;
    act.had_prev = false;
    act.prev = blank_obs();
    hist.stack.push_back(act);
}

void history_record_obs(History &hist, int sid, int hour, bool had_prev, const Obs &prev) {
    trim_history(hist);
    Action act;
    act.kind = "OBS";
    act.sid = sid;
    act.hour = hour;
    act.had_prev = had_prev;
    act.prev = had_prev ? prev : blank_obs();
    hist.stack.push_back(act);
}

string history_undo(History &hist, Store &st) {
    if (hist.stack.empty()) {
        return "";
    }
    Action act = hist.stack.back();
    hist.stack.pop_back();
    if (act.kind == "ADD") {
        store_remove(st, act.sid);
        return "ADD";
    }
    if (act.kind == "DEL") {
        Segment seg = make_segment(act.sid, act.snap.name, act.snap.cls, act.snap.lanes, act.snap.length_m);
        apply_snapshot(seg, act.snap);
        store_add(st, seg);
        return "DEL";
    }
    Segment *seg = store_get(st, act.sid);
    if (seg == nullptr) {
        return "";
    }
    if (act.had_prev) {
        Obs prev = act.prev;
        Obs discarded;
        put_obs(*seg, act.hour, prev.vehicles, prev.speed, prev.occ, discarded);
    } else {
        clear_obs(*seg, act.hour);
    }
    return "OBS";
}
