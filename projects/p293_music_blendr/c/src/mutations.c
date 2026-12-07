#include "app.h"

static const int FADE_MAX = 600000;

static void set_error(char *err, const char *code) {
    snprintf(err, 32, "%s", code);
}

int load_track(Store *store, char **args, int nargs, Track *out, char *err) {
    if (nargs != 5) {
        set_error(err, "ERR SYNTAX");
        return 0;
    }
    if (!valid_id(args[0])) {
        set_error(err, "ERR ARG");
        return 0;
    }
    int numbers[4];
    const char *fields[4] = {"bpm", "pitch", "gain", "dur"};
    int i = 0;
    while (i < 4) {
        int parsed = 0;
        if (!parse_int(args[i + 1], &parsed)) {
            set_error(err, "ERR RANGE");
            return 0;
        }
        int low = 0;
        int high = 0;
        field_bounds(fields[i], &low, &high);
        if (!in_range(parsed, low, high)) {
            set_error(err, "ERR RANGE");
            return 0;
        }
        numbers[i] = parsed;
        i += 1;
    }
    if (store_index(store, args[0]) >= 0) {
        set_error(err, "ERR DUP");
        return 0;
    }
    if (store_size(store) >= store->capacity) {
        set_error(err, "ERR LIMIT");
        return 0;
    }
    memset(out, 0, sizeof(Track));
    snprintf(out->id, ID_MAX, "%s", args[0]);
    out->bpm = numbers[0];
    out->pitch = numbers[1];
    out->gain = numbers[2];
    out->dur = numbers[3];
    store_put(store, out);
    return 1;
}

int set_track(Store *store, char **args, int nargs, char *id_out, char *field_out,
              int *value, char *err) {
    if (nargs != 3) {
        set_error(err, "ERR SYNTAX");
        return 0;
    }
    if (!valid_id(args[0])) {
        set_error(err, "ERR ARG");
        return 0;
    }
    if (!valid_field(args[1])) {
        set_error(err, "ERR ARG");
        return 0;
    }
    int low = 0;
    int high = 0;
    field_bounds(args[1], &low, &high);
    if (!parse_int(args[2], value)) {
        set_error(err, "ERR RANGE");
        return 0;
    }
    if (!in_range(*value, low, high)) {
        set_error(err, "ERR RANGE");
        return 0;
    }
    if (store_index(store, args[0]) < 0) {
        set_error(err, "ERR UNKNOWN");
        return 0;
    }
    snprintf(id_out, ID_MAX, "%s", args[0]);
    snprintf(field_out, FIELD_MAX, "%s", args[1]);
    return 1;
}

int delete_track(Store *store, char **args, int nargs, Track *out, char *err) {
    if (nargs != 1) {
        set_error(err, "ERR SYNTAX");
        return 0;
    }
    if (!valid_id(args[0])) {
        set_error(err, "ERR ARG");
        return 0;
    }
    if (!store_get(store, args[0], out)) {
        set_error(err, "ERR UNKNOWN");
        return 0;
    }
    return 1;
}

int blend_tracks(Store *store, char **args, int nargs, Track *out, char *err) {
    if (nargs != 4) {
        set_error(err, "ERR SYNTAX");
        return 0;
    }
    if (!valid_id(args[0]) || !valid_id(args[1]) || !valid_id(args[2])) {
        set_error(err, "ERR ARG");
        return 0;
    }
    if (store_index(store, args[0]) >= 0) {
        set_error(err, "ERR DUP");
        return 0;
    }
    Track left;
    Track right;
    if (!store_get(store, args[1], &left) || !store_get(store, args[2], &right)) {
        set_error(err, "ERR UNKNOWN");
        return 0;
    }
    int fade = 0;
    if (!parse_int(args[3], &fade)) {
        set_error(err, "ERR ARG");
        return 0;
    }
    if (fade < 0 || fade > FADE_MAX) {
        set_error(err, "ERR RANGE");
        return 0;
    }
    long long span = (long long)left.dur + right.dur;
    long long weighted_bpm = (long long)left.bpm * left.dur +
                             (long long)right.bpm * right.dur;
    long long weighted_gain = (long long)left.gain * left.dur +
                              (long long)right.gain * right.dur;
    int dur = left.dur + right.dur - fade;
    if (dur < 100) {
        dur = 100;
    }
    if (store_size(store) >= store->capacity) {
        set_error(err, "ERR LIMIT");
        return 0;
    }
    memset(out, 0, sizeof(Track));
    snprintf(out->id, ID_MAX, "%s", args[0]);
    out->bpm = (int)(weighted_bpm / span);
    out->pitch = left.pitch;
    out->gain = (int)(weighted_gain / span);
    out->dur = dur;
    return 1;
}
