#include "app.h"

static void fail(char *out, int cap, int code) {
    snprintf(out, (size_t)cap, "ERR %s", err_name(code));
}

void mutations_add(Store *st, History *hist, char *tokens[], int n, char *out, int cap) {
    char rid[MAX_ID];
    char mode[MAX_MODE];
    int dist = 0;
    int start = 0;
    int traffic = 0;
    int code;
    if (n != 6) {
        snprintf(out, (size_t)cap, "ERR ARGS");
        return;
    }
    code = parse_id(tokens[1], rid);
    if (code != ERR_NONE) {
        fail(out, cap, code);
        return;
    }
    code = parse_mode(tokens[2], mode);
    if (code != ERR_NONE) {
        fail(out, cap, code);
        return;
    }
    code = parse_int(tokens[3], 1, 200000, &dist);
    if (code != ERR_NONE) {
        fail(out, cap, code);
        return;
    }
    code = parse_int(tokens[4], 0, 1439, &start);
    if (code != ERR_NONE) {
        fail(out, cap, code);
        return;
    }
    code = parse_int(tokens[5], 0, 100, &traffic);
    if (code != ERR_NONE) {
        fail(out, cap, code);
        return;
    }
    if (store_has(st, rid)) {
        snprintf(out, (size_t)cap, "ERR DUP");
        return;
    }
    Record rec;
    memset(&rec, 0, sizeof(rec));
    strcpy(rec.id, rid);
    strcpy(rec.mode, mode);
    rec.dist = dist;
    rec.start = start;
    rec.traffic = traffic;
    rec.dur = analytics_estimate(mode, dist, start, traffic);
    rec.actual = -1;
    if (!store_insert(st, &rec)) {
        snprintf(out, (size_t)cap, "ERR STATE");
        return;
    }
    history_record_add(hist, rid);
    snprintf(out, (size_t)cap, "OK %s %d", rid, rec.dur);
}

void mutations_upd(Store *st, History *hist, char *tokens[], int n, char *out, int cap) {
    char rid[MAX_ID];
    int dist = 0;
    int traffic = 0;
    int code;
    if (n != 4) {
        snprintf(out, (size_t)cap, "ERR ARGS");
        return;
    }
    code = parse_id(tokens[1], rid);
    if (code != ERR_NONE) {
        fail(out, cap, code);
        return;
    }
    code = parse_int(tokens[2], 1, 200000, &dist);
    if (code != ERR_NONE) {
        fail(out, cap, code);
        return;
    }
    code = parse_int(tokens[3], 0, 100, &traffic);
    if (code != ERR_NONE) {
        fail(out, cap, code);
        return;
    }
    Record *rec = store_get(st, rid);
    if (rec == NULL) {
        snprintf(out, (size_t)cap, "ERR NOENT");
        return;
    }
    Record prev = *rec;
    rec->dist = dist;
    rec->traffic = traffic;
    rec->dur = analytics_estimate(rec->mode, dist, rec->start, traffic);
    rec->actual = -1;
    history_record_update(hist, &prev);
    snprintf(out, (size_t)cap, "OK %s %d", rid, rec->dur);
}

void mutations_del(Store *st, History *hist, char *tokens[], int n, char *out, int cap) {
    char rid[MAX_ID];
    int code;
    if (n != 2) {
        snprintf(out, (size_t)cap, "ERR ARGS");
        return;
    }
    code = parse_id(tokens[1], rid);
    if (code != ERR_NONE) {
        fail(out, cap, code);
        return;
    }
    Record *rec = store_get(st, rid);
    if (rec == NULL) {
        snprintf(out, (size_t)cap, "ERR NOENT");
        return;
    }
    Record prev = *rec;
    store_remove(st, rid);
    history_record_delete(hist, &prev);
    snprintf(out, (size_t)cap, "OK %s", rid);
}

void mutations_done(Store *st, History *hist, char *tokens[], int n, char *out, int cap) {
    char rid[MAX_ID];
    int actual = 0;
    int code;
    if (n != 3) {
        snprintf(out, (size_t)cap, "ERR ARGS");
        return;
    }
    code = parse_id(tokens[1], rid);
    if (code != ERR_NONE) {
        fail(out, cap, code);
        return;
    }
    code = parse_int(tokens[2], 0, 100000, &actual);
    if (code != ERR_NONE) {
        fail(out, cap, code);
        return;
    }
    Record *rec = store_get(st, rid);
    if (rec == NULL) {
        snprintf(out, (size_t)cap, "ERR NOENT");
        return;
    }
    int prev = rec->actual;
    rec->actual = actual;
    history_record_done(hist, rid, prev);
    snprintf(out, (size_t)cap, "OK %s %d", rid, actual - rec->dur);
}
