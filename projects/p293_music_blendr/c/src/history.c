#include "app.h"

static void field_write(Track *track, const char *field, int value) {
    if (strcmp(field, "bpm") == 0) {
        track->bpm = value;
    } else if (strcmp(field, "pitch") == 0) {
        track->pitch = value;
    } else if (strcmp(field, "gain") == 0) {
        track->gain = value;
    } else {
        track->dur = value;
    }
}

void invert(Store *store, const HistoryRecord *record) {
    if (record->kind == 0) {
        Track discarded;
        store_remove(store, record->track.id, &discarded);
        return;
    }
    if (record->kind == 1) {
        store_put(store, &record->track);
        return;
    }
    Track track;
    if (store_get(store, record->track.id, &track)) {
        field_write(&track, record->field, record->old_value);
        store_put(store, &track);
        return;
    }
    track = record->track;
    field_write(&track, record->field, record->old_value);
    store_put(store, &track);
}

int undo(Store *store, History *history, int steps, int *done, char *err) {
    *done = 0;
    if (steps < 1 || steps > UNDO_MAX) {
        snprintf(err, 32, "%s", "ERR RANGE");
        return 0;
    }
    if (history_size(history) < steps) {
        snprintf(err, 32, "%s", "ERR NOHIST");
        return 0;
    }
    while (*done < steps) {
        HistoryRecord record;
        if (!history_pop(history, &record)) {
            break;
        }
        invert(store, &record);
        *done += 1;
    }
    return 1;
}

int parse_steps(char **args, int nargs, int *steps) {
    if (nargs == 0) {
        *steps = 1;
        return 1;
    }
    if (nargs != 1) {
        return 0;
    }
    return parse_int(args[0], steps);
}
