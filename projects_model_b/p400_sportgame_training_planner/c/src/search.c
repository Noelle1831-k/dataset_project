#include "common.h"

static int compare_athletes(const void *left, const void *right)
{
    const Athlete *a = (const Athlete *)left;
    const Athlete *b = (const Athlete *)right;
    if (a->total != b->total) {
        return a->total > b->total ? -1 : 1;
    }
    if (a->completed != b->completed) {
        return a->completed > b->completed ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

int srch_top_k(const Athlete *athletes, int count, int limit, const char *sport,
               Athlete *out, int cap)
{
    int selected = 0;
    for (int i = 0; i < count && selected < cap; i++) {
        if (sport == NULL || strcmp(athletes[i].sport, sport) == 0) {
            out[selected] = athletes[i];
            selected++;
        }
    }
    qsort(out, (size_t)selected, sizeof(Athlete), compare_athletes);
    if (selected > limit) {
        selected = limit;
    }
    return selected;
}

int srch_range_scan(const Athlete *athletes, int count, int64_t low_total,
                    int64_t high_total, Athlete *out, int cap)
{
    int selected = 0;
    for (int i = 0; i < count && selected < cap; i++) {
        if (athletes[i].total >= low_total && athletes[i].total <= high_total) {
            out[selected] = athletes[i];
            selected++;
        }
    }
    return selected;
}
