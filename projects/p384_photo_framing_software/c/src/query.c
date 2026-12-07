#include "app.h"

static int selected(const Store *st, int idx, const char *style_filter, int min_border) {
    if (strcmp(style_filter, "*") != 0 && strcmp(st->frames[idx].style, style_filter) != 0) {
        return 0;
    }
    if (st->frames[idx].border < min_border) {
        return 0;
    }
    return 1;
}

int cmd_list(Store *st, const TokenList *tokens, char *out, int cap) {
    Frame *picked = NULL;
    Frame *ordered = NULL;
    int picked_n = 0;
    int min_border = 0;
    int used = 0;
    if (!st->has_canvas) {
        strcpy(out, "ERR NO_CANVAS");
        return 0;
    }
    if (tokens->n != 4) {
        strcpy(out, "ERR ARG");
        return 0;
    }
    if (!valid_sort(tokens->tok[1])) {
        strcpy(out, "ERR SORT");
        return 0;
    }
    if (strcmp(tokens->tok[2], "*") != 0 && !valid_style(tokens->tok[2])) {
        strcpy(out, "ERR STYLE");
        return 0;
    }
    if (!parse_uint(tokens->tok[3], &min_border)) {
        strcpy(out, "ERR ARG");
        return 0;
    }
    if (st->count > 0) {
        picked = (Frame *)malloc(sizeof(Frame) * (size_t)st->count);
        ordered = (Frame *)malloc(sizeof(Frame) * (size_t)st->count);
        if (picked == NULL || ordered == NULL) {
            free(picked);
            free(ordered);
            strcpy(out, "ERR ARG");
            return 0;
        }
    }
    for (int i = 0; i < st->count; i += 1) {
        if (selected(st, i, tokens->tok[2], min_border)) {
            picked[picked_n] = st->frames[i];
            picked_n += 1;
        }
    }
    sort_frames(picked, picked_n, tokens->tok[1], ordered);
    used += snprintf(out + used, (size_t)(cap - used), "OK LIST %d", picked_n);
    for (int i = 0; i < picked_n; i += 1) {
        char line[160];
        frame_line(&ordered[i], line, 160);
        used += snprintf(out + used, (size_t)(cap - used), "\n%s", line);
        if (used >= cap - 1) {
            break;
        }
    }
    free(picked);
    free(ordered);
    return 1;
}

int find_by_style(const Store *st, const char *style, int *hits, int cap) {
    int n = 0;
    for (int i = 0; i < st->count && n < cap; i += 1) {
        if (strcmp(st->frames[i].style, style) == 0) {
            hits[n] = st->frames[i].id;
            n += 1;
        }
    }
    return n;
}

int border_range(const Store *st, int low, int high, Frame *hits, int cap) {
    int n = 0;
    for (int i = 0; i < st->count && n < cap; i += 1) {
        if (st->frames[i].border >= low && st->frames[i].border <= high) {
            hits[n] = st->frames[i];
            n += 1;
        }
    }
    return n;
}
