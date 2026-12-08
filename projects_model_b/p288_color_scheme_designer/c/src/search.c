#include "common.h"

static int compare_ident(const void *left, const void *right) {
    const Color *a = (const Color *)left;
    const Color *b = (const Color *)right;
    return strcmp(a->ident, b->ident);
}

static int compare_rank(const void *left, const void *right) {
    const Color *a = (const Color *)left;
    const Color *b = (const Color *)right;
    if (a->score != b->score) {
        return (a->score < b->score) ? 1 : -1;
    }
    return strcmp(a->ident, b->ident);
}

int srch_filter(const Color *colors, size_t count, const char *role, int low, int high,
                Color *out) {
    int selected = 0;
    for (size_t index = 0; index < count; ++index) {
        const bool role_match = strcmp(role, "ALL") == 0 ||
                                strcmp(colors[index].role, role) == 0;
        if (role_match && low <= colors[index].lum && colors[index].lum <= high) {
            out[selected] = colors[index];
            ++selected;
        }
    }
    qsort(out, (size_t)selected, sizeof(Color), compare_ident);
    return selected;
}

int srch_leaderboard(const Color *colors, size_t count, int limit, Color *out) {
    if (count > 0) {
        memcpy(out, colors, sizeof(Color) * count);
    }
    qsort(out, count, sizeof(Color), compare_rank);
    int selected = (int)count;
    if (limit >= 0 && limit < selected) {
        selected = limit;
    }
    return selected;
}
