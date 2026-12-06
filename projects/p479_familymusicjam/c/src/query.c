#include "app.h"

int collect_tracks(Store *store, int has_instrument, const char *instrument, Track **rows) {
    int count = 0;
    int i = 0;
    int selected = 0;
    Track *copy = NULL;
    *rows = NULL;
    count = store->count;
    if (count <= 0) {
        return 0;
    }
    copy = (Track *)malloc((size_t)count * sizeof(Track));
    if (copy == NULL) {
        return 0;
    }
    for (i = 0; i < count; i++) {
        const Track *track = &store->items[i];
        if (has_instrument && strcmp(track->instrument, instrument) != 0) {
            continue;
        }
        copy[selected] = *track;
        selected += 1;
    }
    if (selected == 0) {
        free(copy);
        return 0;
    }
    *rows = copy;
    return selected;
}

int parse_list_args(char *tokens[], int n, ListArgs *args, const char **err) {
    char key[MAX_FIELD_LEN + 1];
    args->has_instrument = 0;
    args->instrument[0] = '\0';
    args->sort_key = SORT_ID;
    args->limit = -1;
    *err = NULL;
    if (n >= 2 && strcmp(tokens[1], "*") != 0) {
        if (!is_instrument(tokens[1])) {
            *err = ERR_ARG;
            return 0;
        }
        args->has_instrument = 1;
        to_lower_copy(tokens[1], args->instrument, sizeof(args->instrument));
    }
    if (n >= 3) {
        to_lower_copy(tokens[2], key, sizeof(key));
        if (strcmp(key, "id") == 0) {
            args->sort_key = SORT_ID;
        } else if (strcmp(key, "tempo") == 0) {
            args->sort_key = SORT_TEMPO;
        } else if (strcmp(key, "duration") == 0) {
            args->sort_key = SORT_DURATION;
        } else if (strcmp(key, "score") == 0) {
            args->sort_key = SORT_SCORE;
        } else {
            *err = ERR_ARG;
            return 0;
        }
    }
    if (n >= 4) {
        if (!parse_bounded(tokens[3], 0, 1000, &args->limit)) {
            *err = ERR_RANGE;
            return 0;
        }
    }
    if (n > 4) {
        *err = ERR_SYNTAX;
        return 0;
    }
    return 1;
}

void cmd_list(Store *store, char *tokens[], int n) {
    ListArgs args;
    const char *err = NULL;
    Track *rows = NULL;
    int count = 0;
    int shown = 0;
    int i = 0;
    if (!parse_list_args(tokens, n, &args, &err)) {
        printf("ERR %s\n", err);
        return;
    }
    count = collect_tracks(store, args.has_instrument, args.instrument, &rows);
    order_tracks(rows, count, args.sort_key, 0);
    shown = count;
    if (args.limit >= 0 && args.limit < count) {
        shown = args.limit;
    }
    for (i = 0; i < shown; i++) {
        printf("TRACK %s %s %d %d %d %d %d\n", rows[i].id, rows[i].instrument,
               rows[i].tempo, rows[i].start, rows[i].duration, rows[i].volume,
               rows[i].muted);
    }
    printf("COUNT %d\n", shown);
    free(rows);
}

void cmd_mix(Store *store, char *tokens[], int n) {
    Track *rows = NULL;
    Lane *lanes = NULL;
    int count = 0;
    int lane_count = 0;
    int span = 0;
    int i = 0;
    int j = 0;
    (void)tokens;
    if (n != 1) {
        printf("ERR %s\n", ERR_SYNTAX);
        return;
    }
    count = collect_tracks(store, 0, "", &rows);
    pack_lanes(rows, count, &lanes, &lane_count, &span);
    for (i = 0; i < lane_count; i++) {
        for (j = 0; j < lanes[i].row_count; j++) {
            const Track *track = &lanes[i].rows[j];
            printf("LANE %d %s %d %d\n", i, track->id, track->start,
                   track->start + track->duration);
        }
    }
    printf("LANES %d\n", lane_count);
    printf("SPAN %d\n", span);
    lanes_free(lanes, lane_count);
    free(rows);
}
