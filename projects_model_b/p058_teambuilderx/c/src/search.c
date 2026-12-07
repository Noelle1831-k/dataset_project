#include "common.h"

int srch_filter_sport(const Athlete *players, int count, const char *sport, Athlete *out)
{
    int used = 0;
    for (int index = 0; index < count; index++) {
        if (strcmp(players[index].sport, sport) == 0) {
            out[used] = players[index];
            used++;
        }
    }
    return used;
}

static int compare_ranked(const void *left, const void *right)
{
    const Athlete *a = (const Athlete *)left;
    const Athlete *b = (const Athlete *)right;
    if (a->rating != b->rating) {
        return a->rating > b->rating ? -1 : 1;
    }
    if (a->sessions != b->sessions) {
        return a->sessions > b->sessions ? -1 : 1;
    }
    return strcmp(a->ident, b->ident);
}

int srch_rank_top(const Athlete *players, int count, size_t limit, Athlete *out)
{
    if (limit == 0 || count == 0) {
        return 0;
    }
    Athlete ordered[MAX_PLAYERS];
    int copied = 0;
    for (int index = 0; index < count; index++) {
        ordered[copied++] = players[index];
    }
    qsort(ordered, (size_t)copied, sizeof(Athlete), compare_ranked);
    if ((size_t)copied > limit) {
        copied = (int)limit;
    }
    for (int index = 0; index < copied; index++) {
        out[index] = ordered[index];
    }
    return copied;
}
