#include "app.h"

int in_scale(const Store *st, int pitch)
{
    unsigned int bit;
    if (pitch < 0) {
        return 0;
    }
    bit = 1u << (pitch % 12);
    return (style_mask(st) & bit) != 0;
}

long long note_score(const Store *st, const Note *note)
{
    long long base = (long long)note->dur * (long long)note->vel + (long long)note->pitch * 7;
    if (in_scale(st, note->pitch)) {
        return base + SCALE_BONUS;
    }
    return base;
}

static int row_cmp(const void *left, const void *right)
{
    const RankRow *a = (const RankRow *)left;
    const RankRow *b = (const RankRow *)right;
    if (a->score != b->score) {
        return a->score > b->score ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

int rank_notes(const Store *st, int k, RankRow *rows, int max_rows)
{
    int i;
    int limit = st->count;
    if (limit > max_rows) {
        limit = max_rows;
    }
    for (i = 0; i < limit; i += 1) {
        strcpy(rows[i].id, st->events[i].id);
        rows[i].score = note_score(st, &st->events[i]);
    }
    qsort(rows, (size_t)limit, sizeof(RankRow), row_cmp);
    if (k < limit) {
        limit = k;
    }
    return limit;
}
