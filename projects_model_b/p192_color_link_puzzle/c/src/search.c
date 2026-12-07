#include "common.h"

static int mode_code(const char *mode) {
    if (strcmp(mode, "score") == 0) return 1;
    if (strcmp(mode, "size") == 0) return 2;
    if (strcmp(mode, "color") == 0) return 3;
    return 0;
}

static int compare_links(const Link *a, const Link *b, int mode) {
    if (mode == 1) {
        if (a->score != b->score) return a->score > b->score ? -1 : 1;
        if (a->size != b->size) return a->size > b->size ? -1 : 1;
        return a->seq - b->seq;
    }
    if (mode == 2) {
        if (a->size != b->size) return a->size > b->size ? -1 : 1;
        if (a->score != b->score) return a->score > b->score ? -1 : 1;
        return a->seq - b->seq;
    }
    if (mode == 3) {
        if (a->color != b->color) return a->color < b->color ? -1 : 1;
        if (a->score != b->score) return a->score > b->score ? -1 : 1;
        return a->seq - b->seq;
    }
    return a->seq - b->seq;
}

StatusCode srch_filter(const Link *links, int count, int color, int min_size, Link *out, int *out_count) {
    int kept = 0;
    for (int i = 0; i < count; ++i) {
        if (color >= 0 && links[i].color != color) continue;
        if (min_size >= 0 && links[i].size < min_size) continue;
        out[kept] = links[i];
        kept += 1;
    }
    *out_count = kept;
    return ST_OK;
}

StatusCode srch_select(const Link *links, int count, const char *mode, int limit, Link *out, int *out_count) {
    Link sorted[MAX_LINKS];
    for (int i = 0; i < count; ++i) sorted[i] = links[i];
    int code = mode_code(mode);
    for (int i = 1; i < count; ++i) {
        Link key = sorted[i];
        int j = i - 1;
        while (j >= 0 && compare_links(&key, &sorted[j], code) < 0) {
            sorted[j + 1] = sorted[j];
            j -= 1;
        }
        sorted[j + 1] = key;
    }
    int kept = count < limit ? count : limit;
    for (int i = 0; i < kept; ++i) out[i] = sorted[i];
    *out_count = kept;
    return ST_OK;
}

bool srch_valid_sort(const char *mode) {
    return strcmp(mode, "id") == 0 || strcmp(mode, "score") == 0 ||
           strcmp(mode, "size") == 0 || strcmp(mode, "color") == 0;
}
