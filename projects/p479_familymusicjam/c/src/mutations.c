#include "app.h"

const char *field_value(const char *field, const char *tok, int *out) {
    int low = 0;
    int high = 0;
    long raw = 0;
    if (strcmp(field, "muted") == 0) {
        low = 0;
        high = 1;
    } else if (strcmp(field, "tempo") == 0) {
        low = 40;
        high = 240;
    } else if (strcmp(field, "start") == 0) {
        low = 0;
        high = 120000;
    } else if (strcmp(field, "duration") == 0) {
        low = 100;
        high = 30000;
    } else if (strcmp(field, "volume") == 0) {
        low = 0;
        high = 100;
    } else {
        return ERR_ARG;
    }
    if (!parse_integer(tok, &raw)) {
        return ERR_ARG;
    }
    if (raw < (long)low || raw > (long)high) {
        return ERR_RANGE;
    }
    *out = (int)raw;
    return NULL;
}

void set_field_int(Track *track, const char *field, int value) {
    if (strcmp(field, "tempo") == 0) {
        track->tempo = value;
    } else if (strcmp(field, "start") == 0) {
        track->start = value;
    } else if (strcmp(field, "duration") == 0) {
        track->duration = value;
    } else if (strcmp(field, "volume") == 0) {
        track->volume = value;
    } else if (strcmp(field, "muted") == 0) {
        track->muted = value;
    }
}

void cmd_add(Store *store, History *hist, char *tokens[], int n) {
    int tempo = 0;
    int start = 0;
    int duration = 0;
    int volume = DEFAULT_VOLUME;
    int muted = DEFAULT_MUTED;
    UndoRecord rec;
    Track track;
    char inst[MAX_INSTRUMENT_LEN + 1];
    if (n < 6 || n > 8) {
        printf("ERR %s\n", ERR_SYNTAX);
        return;
    }
    if (!valid_id(tokens[1]) || !is_instrument(tokens[2])) {
        printf("ERR %s\n", ERR_ARG);
        return;
    }
    if (!parse_bounded(tokens[3], 40, 240, &tempo)) {
        printf("ERR %s\n", ERR_RANGE);
        return;
    }
    if (!parse_bounded(tokens[4], 0, 120000, &start)) {
        printf("ERR %s\n", ERR_RANGE);
        return;
    }
    if (!parse_bounded(tokens[5], 100, 30000, &duration)) {
        printf("ERR %s\n", ERR_RANGE);
        return;
    }
    if (n >= 7 && !parse_bounded(tokens[6], 0, 100, &volume)) {
        printf("ERR %s\n", ERR_RANGE);
        return;
    }
    if (n >= 8 && !parse_bounded(tokens[7], 0, 1, &muted)) {
        printf("ERR %s\n", ERR_RANGE);
        return;
    }
    if (store_get(store, tokens[1]) != NULL) {
        printf("ERR %s\n", ERR_DUP);
        return;
    }
    to_lower_copy(tokens[2], inst, sizeof(inst));
    track_init(&track, tokens[1], inst, tempo, start, duration, volume, muted);
    if (!store_add(store, &track)) {
        printf("ERR %s\n", ERR_DUP);
        return;
    }
    memset(&rec, 0, sizeof(rec));
    snprintf(rec.op, sizeof(rec.op), "%s", "ADD");
    snprintf(rec.id, sizeof(rec.id), "%s", tokens[1]);
    rec.field[0] = '\0';
    history_push(hist, &rec);
    printf("OK ADD %s\n", tokens[1]);
}

void cmd_set(Store *store, History *hist, char *tokens[], int n) {
    char field[MAX_FIELD_LEN + 1];
    const char *err = NULL;
    int value = 0;
    UndoRecord rec;
    Track *track = NULL;
    if (n != 4) {
        printf("ERR %s\n", ERR_SYNTAX);
        return;
    }
    if (!valid_id(tokens[1])) {
        printf("ERR %s\n", ERR_ARG);
        return;
    }
    to_lower_copy(tokens[2], field, sizeof(field));
    if (!is_field(field)) {
        printf("ERR %s\n", ERR_ARG);
        return;
    }
    track = store_get(store, tokens[1]);
    if (track == NULL) {
        printf("ERR %s\n", ERR_MISSING);
        return;
    }
    memset(&rec, 0, sizeof(rec));
    snprintf(rec.op, sizeof(rec.op), "%s", "SET");
    snprintf(rec.id, sizeof(rec.id), "%s", tokens[1]);
    snprintf(rec.field, sizeof(rec.field), "%s", field);
    if (strcmp(field, "instrument") == 0) {
        if (!is_instrument(tokens[3])) {
            printf("ERR %s\n", ERR_ARG);
            return;
        }
        snprintf(rec.prev_text, sizeof(rec.prev_text), "%s", track->instrument);
        to_lower_copy(tokens[3], track->instrument, sizeof(track->instrument));
    } else {
        err = field_value(field, tokens[3], &value);
        if (err != NULL) {
            printf("ERR %s\n", err);
            return;
        }
        if (strcmp(field, "tempo") == 0) {
            rec.prev = track->tempo;
        } else if (strcmp(field, "start") == 0) {
            rec.prev = track->start;
        } else if (strcmp(field, "duration") == 0) {
            rec.prev = track->duration;
        } else if (strcmp(field, "volume") == 0) {
            rec.prev = track->volume;
        } else {
            rec.prev = track->muted;
        }
        set_field_int(track, field, value);
    }
    history_push(hist, &rec);
    printf("OK SET %s\n", tokens[1]);
}

void cmd_del(Store *store, History *hist, char *tokens[], int n) {
    UndoRecord rec;
    Track track;
    if (n != 2) {
        printf("ERR %s\n", ERR_SYNTAX);
        return;
    }
    if (!valid_id(tokens[1])) {
        printf("ERR %s\n", ERR_ARG);
        return;
    }
    if (!store_remove(store, tokens[1], &track)) {
        printf("ERR %s\n", ERR_MISSING);
        return;
    }
    memset(&rec, 0, sizeof(rec));
    snprintf(rec.op, sizeof(rec.op), "%s", "DEL");
    snprintf(rec.id, sizeof(rec.id), "%s", tokens[1]);
    rec.field[0] = '\0';
    rec.track = track;
    history_push(hist, &rec);
    printf("OK DEL %s\n", tokens[1]);
}
