#include "app.h"

void op_def(Store *store, History *history, int argc, char **argv, char *out) {
    if (argc != 4) {
        snprintf(out, OUT_LEN, "ERR SYNTAX");
        return;
    }
    if (!valid_id(argv[0]) || !valid_title(argv[1]) || !valid_style(argv[3])) {
        snprintf(out, OUT_LEN, "ERR ARG");
        return;
    }
    int rate = 0;
    if (!parse_int(argv[2], &rate) || !in_range(rate, 8000, 192000)) {
        snprintf(out, OUT_LEN, "ERR ARG");
        return;
    }
    if (store_has(store, argv[0])) {
        snprintf(out, OUT_LEN, "ERR DUPLICATE");
        return;
    }
    Track track;
    make_track(&track, argv[0], argv[1], rate, argv[3]);
    if (!store_add(store, &track)) {
        snprintf(out, OUT_LEN, "ERR FULL");
        return;
    }
    record_def(history, argv[0]);
    snprintf(out, OUT_LEN, "OK DEF %s", argv[0]);
}

void op_push(Store *store, History *history, int argc, char **argv, char *out) {
    if (argc < 2 || argc > MAX_PUSH + 1) {
        snprintf(out, OUT_LEN, "ERR SYNTAX");
        return;
    }
    int values[MAX_PUSH];
    int added = 0;
    for (int index = 1; index < argc; index += 1) {
        int value = 0;
        if (!parse_int(argv[index], &value)) {
            snprintf(out, OUT_LEN, "ERR ARG");
            return;
        }
        values[added] = value;
        added += 1;
    }
    for (int index = 0; index < added; index += 1) {
        if (!amplitude_ok(values[index])) {
            snprintf(out, OUT_LEN, "ERR RANGE");
            return;
        }
    }
    Track *track = store_find(store, argv[0]);
    if (track == NULL) {
        snprintf(out, OUT_LEN, "ERR NOT_FOUND");
        return;
    }
    if (track->count + added > MAX_SAMPLES) {
        snprintf(out, OUT_LEN, "ERR FULL");
        return;
    }
    int prev = track->count;
    for (int index = 0; index < added; index += 1) {
        track->samples[track->count] = values[index];
        track->count += 1;
    }
    record_push(history, argv[0], prev);
    snprintf(out, OUT_LEN, "OK PUSH %s %d %d", argv[0], added, track->count);
}

void op_view(Store *store, History *history, int argc, char **argv, char *out) {
    if (argc != 4) {
        snprintf(out, OUT_LEN, "ERR SYNTAX");
        return;
    }
    int zoom = 0;
    int pan = 0;
    int rot = 0;
    if (!parse_int(argv[1], &zoom) || !parse_int(argv[2], &pan) ||
        !parse_int(argv[3], &rot)) {
        snprintf(out, OUT_LEN, "ERR RANGE");
        return;
    }
    if (!in_range(zoom, 100, 1600) || !in_range(pan, 0, 100000) ||
        !in_range(rot, -180, 180)) {
        snprintf(out, OUT_LEN, "ERR RANGE");
        return;
    }
    Track *track = store_find(store, argv[0]);
    if (track == NULL) {
        snprintf(out, OUT_LEN, "ERR NOT_FOUND");
        return;
    }
    record_view(history, argv[0], track->zoom, track->pan, track->rot);
    track->zoom = zoom;
    track->pan = pan;
    track->rot = rot;
    snprintf(out, OUT_LEN, "OK VIEW %s %d %d %d", argv[0], zoom, pan, rot);
}

void op_drop(Store *store, History *history, int argc, char **argv, char *out) {
    if (argc != 1) {
        snprintf(out, OUT_LEN, "ERR SYNTAX");
        return;
    }
    Track *track = store_find(store, argv[0]);
    if (track == NULL) {
        snprintf(out, OUT_LEN, "ERR NOT_FOUND");
        return;
    }
    record_drop(history, track);
    store_drop(store, argv[0]);
    snprintf(out, OUT_LEN, "OK DROP %s", argv[0]);
}
