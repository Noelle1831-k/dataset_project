#include "common.h"

static int compare_filter(const void *left, const void *right)
{
    const Ninja *a = *(const Ninja *const *)left;
    const Ninja *b = *(const Ninja *const *)right;

    if (a->score != b->score) {
        return a->score > b->score ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

static int compare_rank(const void *left, const void *right)
{
    const Ninja *a = *(const Ninja *const *)left;
    const Ninja *b = *(const Ninja *const *)right;

    if (a->score != b->score) {
        return a->score > b->score ? -1 : 1;
    }
    if (a->missions != b->missions) {
        return a->missions > b->missions ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

void srch_filter(Registry *reg, int64_t minimum, FilterStatus wanted)
{
    const Ninja *all[REG_CAP];
    const Ninja *rows[REG_CAP];
    size_t total;
    size_t count = 0;
    size_t i;

    total = reg_snapshot(reg, all, REG_CAP);
    for (i = 0; i < total; i++) {
        if (all[i]->score < minimum) {
            continue;
        }
        if (wanted == FILTER_ACTIVE && all[i]->state != NINJA_ACTIVE) {
            continue;
        }
        if (wanted == FILTER_DOWN && all[i]->state != NINJA_DOWN) {
            continue;
        }
        rows[count++] = all[i];
    }
    qsort(rows, count, sizeof(rows[0]), compare_filter);
    printf("OK FILTER count=%zu\n", count);
    for (i = 0; i < count; i++) {
        printf("NINJA id=%s name=%s score=%" PRId64 " hp=%d stamina=%d stealth=%d "
               "missions=%" PRId64 " status=%s\n",
               rows[i]->id, rows[i]->name, rows[i]->score, rows[i]->hp,
               rows[i]->stamina, rows[i]->stealth, rows[i]->missions,
               dom_state_name(rows[i]->state));
    }
}

void srch_rank(Registry *reg, int64_t limit)
{
    const Ninja *all[REG_CAP];
    const Ninja *rows[REG_CAP];
    size_t total;
    size_t count;
    size_t i;
    size_t shown;

    total = reg_snapshot(reg, all, REG_CAP);
    for (i = 0; i < total; i++) {
        rows[i] = all[i];
    }
    count = total;
    qsort(rows, count, sizeof(rows[0]), compare_rank);
    shown = count;
    if (limit < (int64_t)shown) {
        shown = (size_t)limit;
    }
    printf("OK RANK count=%zu\n", shown);
    for (i = 0; i < shown; i++) {
        printf("RANK rank=%zu id=%s score=%" PRId64 " missions=%" PRId64 " tier=%s\n",
               i + 1, rows[i]->id, rows[i]->score, rows[i]->missions,
               dom_tier_for(rows[i]->score));
    }
}
