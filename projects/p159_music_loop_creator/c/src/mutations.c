#include "app.h"

void do_add(Store *store, History *history, TokenList *args, char *out, size_t cap) {
    if (args->count != 3) {
        snprintf(out, cap, "ERR ARGS");
        return;
    }
    const char *track_id = args->tokens[0];
    const char *instrument = args->tokens[1];
    const char *pattern_token = args->tokens[2];
    if (!valid_id(track_id)) {
        snprintf(out, cap, "ERR ID");
        return;
    }
    if (store_has(store, track_id)) {
        snprintf(out, cap, "ERR EXISTS");
        return;
    }
    if (store_is_full(store)) {
        snprintf(out, cap, "ERR FULL");
        return;
    }
    if (!valid_instrument(instrument)) {
        snprintf(out, cap, "ERR INSTRUMENT");
        return;
    }
    int beats = 0;
    if (!parse_pattern(pattern_token, &beats)) {
        snprintf(out, cap, "ERR PATTERN");
        return;
    }
    Track track;
    memset(&track, 0, sizeof(track));
    snprintf(track.id, MAX_ID, "%s", track_id);
    lower_copy(instrument, track.instrument, MAX_INSTRUMENT);
    snprintf(track.pattern, MAX_PATTERN, "%s", pattern_token);
    track.beats = beats;
    track.bars = (beats + 3) / 4;
    track.gain = 80;
    track.active = 1;
    store_put(store, &track);
    push_remove(history, track_id);
    snprintf(out, cap, "OK ADD %s %d %d", track_id, beats, track.bars);
}

void do_set(Store *store, History *history, TokenList *args, char *out, size_t cap) {
    if (args->count != 3) {
        snprintf(out, cap, "ERR ARGS");
        return;
    }
    const char *track_id = args->tokens[0];
    const char *value = args->tokens[2];
    Track *track = store_get(store, track_id);
    if (track == NULL) {
        snprintf(out, cap, "ERR NOID");
        return;
    }
    char field[MAX_INSTRUMENT];
    lower_copy(args->tokens[1], field, sizeof(field));
    Track old = *track;
    if (strcmp(field, "gain") == 0) {
        int gain = 0;
        if (!parse_int_token(value, 0, 100, &gain)) {
            snprintf(out, cap, "ERR VALUE");
            return;
        }
        track->gain = gain;
    } else if (strcmp(field, "active") == 0) {
        int active = 0;
        if (!parse_active(value, &active)) {
            snprintf(out, cap, "ERR VALUE");
            return;
        }
        track->active = active;
    } else if (strcmp(field, "instrument") == 0) {
        if (!valid_instrument(value)) {
            snprintf(out, cap, "ERR VALUE");
            return;
        }
        lower_copy(value, track->instrument, MAX_INSTRUMENT);
    } else if (strcmp(field, "pattern") == 0) {
        int beats = 0;
        if (!parse_pattern(value, &beats)) {
            snprintf(out, cap, "ERR VALUE");
            return;
        }
        snprintf(track->pattern, MAX_PATTERN, "%s", value);
        track->beats = beats;
        track->bars = (beats + 3) / 4;
    } else {
        snprintf(out, cap, "ERR FIELD");
        return;
    }
    push_restore(history, &old);
    snprintf(out, cap, "OK SET %s %s", track_id, field);
}

void do_del(Store *store, History *history, TokenList *args, char *out, size_t cap) {
    if (args->count != 1) {
        snprintf(out, cap, "ERR ARGS");
        return;
    }
    const char *track_id = args->tokens[0];
    Track *track = store_get(store, track_id);
    if (track == NULL) {
        snprintf(out, cap, "ERR NOID");
        return;
    }
    Track snapshot = *track;
    store_remove(store, track_id);
    push_restore(history, &snapshot);
    snprintf(out, cap, "OK DEL %s", track_id);
}

void do_tempo(Store *store, History *history, TokenList *args, char *out, size_t cap) {
    if (args->count != 1) {
        snprintf(out, cap, "ERR ARGS");
        return;
    }
    int bpm = 0;
    if (!parse_int_token(args->tokens[0], 40, 300, &bpm)) {
        snprintf(out, cap, "ERR RANGE");
        return;
    }
    int old = store->tempo;
    store->tempo = bpm;
    push_tempo(history, old);
    snprintf(out, cap, "OK TEMPO %d", bpm);
}
