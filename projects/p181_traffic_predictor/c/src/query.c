#include "app.h"

Segment *query_find(Store *st, const char *tok, const char **err) {
    int sid = 0;
    if (!parse_int(tok, &sid)) {
        *err = "ERR TYPE";
        return NULL;
    }
    Segment *seg = store_find(st, sid);
    if (seg == NULL) {
        *err = "ERR NOTFOUND";
        return NULL;
    }
    *err = NULL;
    return seg;
}

int query_match(const Segment *seg, const char *cls, int min_len, int max_len) {
    if (strcmp(cls, "*") != 0 && strcmp(seg->cls, cls) != 0) {
        return 0;
    }
    if (seg->length_m < min_len) {
        return 0;
    }
    if (seg->length_m > max_len) {
        return 0;
    }
    return 1;
}

void sort_by_length(Segment **rows, int n) {
    int a = 1;
    while (a < n) {
        Segment *cur = rows[a];
        int b = a - 1;
        while (b >= 0) {
            Segment *left = rows[b];
            if (left->length_m < cur->length_m) {
                break;
            }
            if (left->length_m == cur->length_m && left->sid < cur->sid) {
                break;
            }
            rows[b + 1] = left;
            b -= 1;
        }
        rows[b + 1] = cur;
        a += 1;
    }
}

int observed_hours(const Segment *seg, int *hours, const Obs **slots, int cap) {
    int n = 0;
    int hour = 0;
    while (hour < 24) {
        if (seg->obs[hour].used && n < cap) {
            hours[n] = hour;
            slots[n] = &seg->obs[hour];
            n += 1;
        }
        hour += 1;
    }
    return n;
}

void cmd_query(Store *st, char *tokens[], char *out, int cap) {
    char *cls = tokens[1];
    if (strcmp(cls, "*") != 0 && !parse_class(cls)) {
        out_add(out, cap, "ERR TYPE");
        return;
    }
    int min_len = 0;
    const char *err = NULL;
    if (!parse_bounded(tokens[2], 0, MAX_ID, &min_len, &err)) {
        out_add(out, cap, "%s", err);
        return;
    }
    int max_len = 0;
    if (!parse_bounded(tokens[3], 0, MAX_ID, &max_len, &err)) {
        out_add(out, cap, "%s", err);
        return;
    }
    if (min_len > max_len) {
        out_add(out, cap, "ERR RANGE");
        return;
    }
    Segment *all[MAX_SEGMENTS];
    int total = store_collect(st, all, MAX_SEGMENTS);
    Segment *hits[MAX_SEGMENTS];
    int n = 0;
    int i = 0;
    while (i < total) {
        if (query_match(all[i], cls, min_len, max_len)) {
            hits[n] = all[i];
            n += 1;
        }
        i += 1;
    }
    sort_by_length(hits, n);
    int first = 1;
    i = 0;
    while (i < n) {
        out_add(out, cap, "%sSEG %d %s %s %d %d", first ? "" : "\n", hits[i]->sid,
                hits[i]->name, hits[i]->cls, hits[i]->lanes, hits[i]->length_m);
        first = 0;
        i += 1;
    }
    out_add(out, cap, "%sTOTAL %d", first ? "" : "\n", n);
}
