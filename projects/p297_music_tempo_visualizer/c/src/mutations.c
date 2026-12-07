#include "app.h"

static Outcome failure(const char *code) {
    Outcome out;
    memset(&out, 0, sizeof(out));
    out.ok = false;
    strncpy(out.code, code, sizeof(out.code) - 1);
    return out;
}

static Outcome success(const char *text, const char *op, const char *id,
                       long long ms, long long bpm) {
    Outcome out;
    memset(&out, 0, sizeof(out));
    out.ok = true;
    strncpy(out.text, text, sizeof(out.text) - 1);
    strncpy(out.inverse.op, op, sizeof(out.inverse.op) - 1);
    strncpy(out.inverse.id, id, MAX_ID);
    out.inverse.ms = ms;
    out.inverse.bpm = bpm;
    return out;
}

Outcome do_load(Store *store, char *args[], int nargs) {
    if (nargs != 2) {
        return failure("E_ARG");
    }
    const char *tid = args[0];
    if (!valid_track_id(tid)) {
        return failure("E_ARG");
    }
    int base = 0;
    if (!parse_bpm(args[1], 40, 240, &base)) {
        return failure("E_ARG");
    }
    if (store_find(store, tid) != NULL) {
        return failure("E_EXISTS");
    }
    store_create(store, tid, base);
    char text[160];
    snprintf(text, sizeof(text), "OK LOAD %s %d", tid, base);
    return success(text, "DROP", tid, 0, 0);
}

Outcome do_sample(Store *store, char *args[], int nargs) {
    if (nargs != 3) {
        return failure("E_ARG");
    }
    const char *tid = args[0];
    Track *track = store_find(store, tid);
    if (track == NULL) {
        return failure("E_NOENT");
    }
    long long ms = 0;
    int bpm = 0;
    if (!parse_ms(args[1], &ms) || !parse_bpm(args[2], 20, 300, &bpm)) {
        return failure("E_ARG");
    }
    if (ms <= track_last_ms(track)) {
        return failure("E_ORDER");
    }
    track_add_sample(track, ms, bpm);
    char text[160];
    snprintf(text, sizeof(text), "OK SAMPLE %s %lld %d", tid, ms, bpm);
    return success(text, "REMSAMPLE", tid, ms, 0);
}

Outcome do_set(Store *store, char *args[], int nargs) {
    if (nargs != 3) {
        return failure("E_ARG");
    }
    const char *tid = args[0];
    Track *track = store_find(store, tid);
    if (track == NULL) {
        return failure("E_NOENT");
    }
    long long ms = 0;
    int bpm = 0;
    if (!parse_ms(args[1], &ms) || !parse_bpm(args[2], 20, 300, &bpm)) {
        return failure("E_ARG");
    }
    int pos = track_index_of(track, ms);
    if (pos < 0) {
        return failure("E_MISS");
    }
    int old = track->samples[pos].bpm;
    track_set_sample(track, ms, bpm);
    char text[160];
    snprintf(text, sizeof(text), "OK SET %s %lld %d", tid, ms, bpm);
    return success(text, "SET", tid, ms, old);
}

Outcome do_del(Store *store, char *args[], int nargs) {
    if (nargs != 2) {
        return failure("E_ARG");
    }
    const char *tid = args[0];
    Track *track = store_find(store, tid);
    if (track == NULL) {
        return failure("E_NOENT");
    }
    long long ms = 0;
    if (!parse_ms(args[1], &ms)) {
        return failure("E_ARG");
    }
    int pos = track_index_of(track, ms);
    if (pos < 0) {
        return failure("E_MISS");
    }
    int old = track->samples[pos].bpm;
    track_del_sample(track, ms);
    char text[160];
    snprintf(text, sizeof(text), "OK DEL %s %lld", tid, ms);
    return success(text, "ADD", tid, ms, old);
}
