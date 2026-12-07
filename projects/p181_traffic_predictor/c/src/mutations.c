#include "app.h"

void cmd_add(Store *st, History *hist, char *tokens[], char *out, int cap) {
    int sid = 0;
    const char *err = NULL;
    if (!parse_bounded(tokens[1], 1, MAX_ID, &sid, &err)) {
        out_add(out, cap, "%s", err);
        return;
    }
    if (!valid_name(tokens[2])) {
        out_add(out, cap, "ERR TYPE");
        return;
    }
    if (!parse_class(tokens[3])) {
        out_add(out, cap, "ERR TYPE");
        return;
    }
    int lanes = 0;
    if (!parse_bounded(tokens[4], 1, MAX_LANES, &lanes, &err)) {
        out_add(out, cap, "%s", err);
        return;
    }
    int length_m = 0;
    if (!parse_bounded(tokens[5], 10, 100000, &length_m, &err)) {
        out_add(out, cap, "%s", err);
        return;
    }
    if (store_find(st, sid) != NULL) {
        out_add(out, cap, "ERR DUP");
        return;
    }
    if (st->count >= MAX_SEGMENTS) {
        out_add(out, cap, "ERR FULL");
        return;
    }
    Segment *seg = store_alloc(st, sid, tokens[2], tokens[3], lanes, length_m);
    if (seg == NULL) {
        out_add(out, cap, "ERR FULL");
        return;
    }
    history_record_add(hist, sid);
    out_add(out, cap, "OK ADD %d", sid);
}

void cmd_obs(Store *st, History *hist, char *tokens[], char *out, int cap) {
    int sid = 0;
    const char *err = NULL;
    if (!parse_bounded(tokens[1], 1, MAX_ID, &sid, &err)) {
        out_add(out, cap, "%s", err);
        return;
    }
    Segment *seg = store_find(st, sid);
    if (seg == NULL) {
        out_add(out, cap, "ERR NOTFOUND");
        return;
    }
    int hour = 0;
    if (!parse_bounded(tokens[2], 0, MAX_HOUR, &hour, &err)) {
        out_add(out, cap, "%s", err);
        return;
    }
    int vehicles = 0;
    if (!parse_bounded(tokens[3], 0, 100000, &vehicles, &err)) {
        out_add(out, cap, "%s", err);
        return;
    }
    int speed = 0;
    if (!parse_bounded(tokens[4], 0, 200, &speed, &err)) {
        out_add(out, cap, "%s", err);
        return;
    }
    int occ = 0;
    if (!parse_bounded(tokens[5], 0, 10000, &occ, &err)) {
        out_add(out, cap, "%s", err);
        return;
    }
    Obs prev;
    memset(&prev, 0, sizeof(Obs));
    int had_prev = put_obs(seg, hour, vehicles, speed, occ, &prev);
    history_record_obs(hist, sid, hour, had_prev, &prev);
    out_add(out, cap, "OK OBS %d %d %d", sid, hour, vehicles);
}

void cmd_del(Store *st, History *hist, char *tokens[], char *out, int cap) {
    int sid = 0;
    const char *err = NULL;
    if (!parse_bounded(tokens[1], 1, MAX_ID, &sid, &err)) {
        out_add(out, cap, "%s", err);
        return;
    }
    Segment *seg = store_find(st, sid);
    if (seg == NULL) {
        out_add(out, cap, "ERR NOTFOUND");
        return;
    }
    history_record_del(hist, seg);
    store_remove(st, sid);
    out_add(out, cap, "OK DEL %d", sid);
}

void cmd_undo(Store *st, History *hist, char *out, int cap) {
    history_undo(hist, st, out, cap);
}
