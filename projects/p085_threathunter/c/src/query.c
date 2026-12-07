#include "app.h"

int event_passes(const Event *event, const char *cat, int lo, int hi) {
    if (strcmp(cat, "ALL") != 0 && strcmp(event->cat, cat) != 0) {
        return 0;
    }
    if (event->score < lo) {
        return 0;
    }
    if (event->score > hi) {
        return 0;
    }
    return 1;
}

void row_text(const Event *event, char *out, size_t cap) {
    snprintf(out, cap, "%d %s %s %d %d", event->eid, event->host, event->cat,
             event->score, event->ts);
}

int scan_events(Store *store, const char *cat, int lo, int hi, Event *out) {
    int total = collect_values(store, out);
    int kept = 0;
    int i = 0;
    while (i < total) {
        if (event_passes(&out[i], cat, lo, hi)) {
            if (kept != i) {
                out[kept] = out[i];
            }
            kept += 1;
        }
        i += 1;
    }
    return kept;
}

void cmd_find(Store *store, const TokenList *args) {
    if (args->count != 3) {
        printf("ERR E_CMD\n");
        return;
    }
    const char *cat = args->items[0];
    if (strcmp(cat, "ALL") != 0 && !valid_category(cat)) {
        printf("ERR E_CAT\n");
        return;
    }
    int lo = 0;
    if (!parse_integer(args->items[1], SCORE_MIN, SCORE_MAX, &lo)) {
        printf("ERR E_RANGE\n");
        return;
    }
    int hi = 0;
    if (!parse_integer(args->items[2], SCORE_MIN, SCORE_MAX, &hi)) {
        printf("ERR E_RANGE\n");
        return;
    }
    if (lo > hi) {
        printf("ERR E_RANGE\n");
        return;
    }
    static Event rows[MAX_EVENTS];
    int kept = scan_events(store, cat, lo, hi, rows);
    printf("OK %d\n", kept);
    int i = 0;
    while (i < kept) {
        char line[160];
        row_text(&rows[i], line, sizeof(line));
        printf("%s\n", line);
        i += 1;
    }
}
