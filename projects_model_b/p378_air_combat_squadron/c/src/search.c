#include "common.h"

static int srch_compare_id(const void *left, const void *right) {
    const Unit *a = *(const Unit *const *)left;
    const Unit *b = *(const Unit *const *)right;
    return strcmp(a->ident, b->ident);
}

static int srch_compare_rank(const void *left, const void *right) {
    const Unit *a = *(const Unit *const *)left;
    const Unit *b = *(const Unit *const *)right;
    if (a->score != b->score) return a->score > b->score ? -1 : 1;
    return strcmp(a->ident, b->ident);
}

void srch_render(const Unit *unit) {
    printf("UNIT id=%s role=%s status=%s hp=%" PRId64 " fuel=%" PRId64
        " ammo=%" PRId64 " score=%" PRId64 " sorties=%" PRId64 "\n",
        unit->ident, unit->role, unit->status, unit->hp, unit->fuel,
        unit->ammo, unit->score, unit->sorties);
}

void srch_filter(Registry *reg, const char *role, const char *status,
    int has_score, int64_t min_score) {
    Unit *all[MAX_UNITS];
    Unit *rows[MAX_UNITS];
    int count = reg_ordered(reg, all, MAX_UNITS);
    int shown = 0;
    for (int index = 0; index < count; index++) {
        Unit *unit = all[index];
        if (role != NULL && strcmp(unit->role, role) != 0) continue;
        if (status != NULL && strcmp(unit->status, status) != 0) continue;
        if (has_score && unit->score < min_score) continue;
        rows[shown++] = unit;
    }
    qsort(rows, (size_t)shown, sizeof(Unit *), srch_compare_id);
    printf("RESULT count=%d\n", shown);
    for (int index = 0; index < shown; index++) srch_render(rows[index]);
}

void srch_leaderboard(Registry *reg, int64_t limit) {
    Unit *rows[MAX_UNITS];
    int count = reg_ordered(reg, rows, MAX_UNITS);
    qsort(rows, (size_t)count, sizeof(Unit *), srch_compare_rank);
    int shown = count;
    if (limit < (int64_t)shown) shown = (int)limit;
    printf("LEADERBOARD count=%d\n", shown);
    for (int index = 0; index < shown; index++) {
        printf("RANK rank=%d id=%s score=%" PRId64 "\n", index + 1,
            rows[index]->ident, rows[index]->score);
    }
}
