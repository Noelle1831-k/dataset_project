#include "app.h"

bool add_track(Store *store, History *history, char **args, int nargs,
               Track *out, char *error) {
    int fields[6];
    if (nargs != 6) {
        strcpy(error, "ERR ARGS");
        return false;
    }
    if (!parse_track_args(args, nargs, fields)) {
        strcpy(error, "ERR RANGE");
        return false;
    }
    if (store_has(store, fields[0])) {
        strcpy(error, "ERR EXISTS");
        return false;
    }
    out->id = fields[0];
    out->bpm = fields[1];
    out->energy = fields[2];
    out->acoustic = fields[3];
    out->valence = fields[4];
    out->duration = fields[5];
    if (!store_add(store, out)) {
        strcpy(error, "ERR EXISTS");
        return false;
    }
    history_record(history, "ADD", out->id, false, NULL);
    return true;
}

bool update_track(Store *store, History *history, char **args, int nargs,
                  Track *out, char *error) {
    int fields[6];
    Track before;
    Track *current = NULL;
    if (nargs != 6) {
        strcpy(error, "ERR ARGS");
        return false;
    }
    if (!parse_track_args(args, nargs, fields)) {
        strcpy(error, "ERR RANGE");
        return false;
    }
    current = store_get(store, fields[0]);
    if (current == NULL) {
        strcpy(error, "ERR NOT_FOUND");
        return false;
    }
    before = *current;
    current->bpm = fields[1];
    current->energy = fields[2];
    current->acoustic = fields[3];
    current->valence = fields[4];
    current->duration = fields[5];
    history_record(history, "UPDATE", current->id, true, &before);
    *out = *current;
    return true;
}

bool delete_track(Store *store, History *history, char **args, int nargs,
                  int *track_id, char *error) {
    Track before;
    Track *current = NULL;
    if (nargs != 1) {
        strcpy(error, "ERR ARGS");
        return false;
    }
    if (!parse_id(args[0], track_id)) {
        strcpy(error, "ERR RANGE");
        return false;
    }
    current = store_get(store, *track_id);
    if (current == NULL) {
        strcpy(error, "ERR NOT_FOUND");
        return false;
    }
    before = *current;
    store_remove(store, *track_id);
    history_record(history, "DEL", *track_id, true, &before);
    return true;
}
