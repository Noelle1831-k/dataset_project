#include "common.h"

static const char *sort_key_g = "words";
static int descending_g = 1;

static int compare_notes(const void *left, const void *right) {
    const Note *a = (const Note *)left;
    const Note *b = (const Note *)right;
    int order;
    if (strcmp(sort_key_g, "id") == 0) {
        order = strcmp(a->id, b->id);
        return descending_g ? -order : order;
    }
    int64_t av = strcmp(sort_key_g, "version") == 0 ? a->version : a->words;
    int64_t bv = strcmp(sort_key_g, "version") == 0 ? b->version : b->words;
    if (av < bv) {
        return descending_g ? 1 : -1;
    }
    if (av > bv) {
        return descending_g ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

ErrorCode srch_filter(const Note *notes, size_t count, const char *owner,
                      const char *tag, bool has_min, int64_t min_words,
                      const char *sort_key, const char *order, bool has_top,
                      int64_t top, Note **out, size_t *out_count) {
    Note *selected;
    size_t used = 0;
    *out = NULL;
    *out_count = 0;
    selected = (Note *)malloc((count == 0 ? 1 : count) * sizeof(Note));
    if (selected == NULL) {
        return ERR_STATE;
    }
    for (size_t index = 0; index < count; ++index) {
        if (!dom_is_active(&notes[index])) {
            continue;
        }
        if (owner != NULL && strcmp(notes[index].owner, owner) != 0) {
            continue;
        }
        if (tag != NULL && strcmp(notes[index].tag, tag) != 0) {
            continue;
        }
        if (has_min && notes[index].words < min_words) {
            continue;
        }
        selected[used++] = notes[index];
    }
    sort_key_g = sort_key;
    descending_g = strcmp(order, "desc") == 0;
    qsort(selected, used, sizeof(Note), compare_notes);
    if (has_top && (int64_t)used > top) {
        used = (size_t)top;
    }
    *out = selected;
    *out_count = used;
    return ERR_NONE;
}

static int compare_rows(const void *left, const void *right) {
    const OwnerRow *a = (const OwnerRow *)left;
    const OwnerRow *b = (const OwnerRow *)right;
    if (a->words != b->words) {
        return a->words > b->words ? -1 : 1;
    }
    if (a->notes != b->notes) {
        return a->notes > b->notes ? -1 : 1;
    }
    return strcmp(a->owner, b->owner);
}

ErrorCode srch_leaderboard(const Note *notes, size_t count, bool has_top,
                           int64_t top, OwnerRow **out, size_t *out_count) {
    OwnerRow *rows;
    size_t used = 0;
    *out = NULL;
    *out_count = 0;
    rows = (OwnerRow *)malloc((count == 0 ? 1 : count) * sizeof(OwnerRow));
    if (rows == NULL) {
        return ERR_STATE;
    }
    for (size_t index = 0; index < count; ++index) {
        size_t slot = 0;
        if (!dom_is_active(&notes[index])) {
            continue;
        }
        while (slot < used && strcmp(rows[slot].owner, notes[index].owner) != 0) {
            slot += 1;
        }
        if (slot == used) {
            memset(&rows[used], 0, sizeof(OwnerRow));
            snprintf(rows[used].owner, sizeof(rows[used].owner), "%s",
                     notes[index].owner);
            used += 1;
        }
        rows[slot].notes += 1;
        rows[slot].words += notes[index].words;
    }
    qsort(rows, used, sizeof(OwnerRow), compare_rows);
    if (has_top && (int64_t)used > top) {
        used = (size_t)top;
    }
    *out = rows;
    *out_count = used;
    return ERR_NONE;
}
